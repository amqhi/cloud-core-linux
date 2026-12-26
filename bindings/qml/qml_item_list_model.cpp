#include "qml_item_list_model.h"

#include <QColor>
#include <QFileInfo>
#include <QUrl>
#include <algorithm>
#include <cctype>
#include <iterator>

#include "qml_core.h"
#include "qml_notifier.h"
#include "qt_uuid.h"
#include "folder_metadata.h"
#include "item.h"
#include "notifier.h"
#include "qt_network_provider.h"

namespace
{

    ItemManager& itemManager()
    {
        return dynamic_cast<ItemManager&>(QmlCore::instance()->getInstance().item_manager());
    }

    /** Whether the event can change the row count, order or contents of an item list. */
    bool affectsItemList(const int code)
    {
        switch (code)
        {
        case event_code::LOGIN_SUCCESS:
        case event_code::LOGOUT_SUCCESS:
        case event_code::USER_SWITCHED:
        case event_code::REFRESH_SUCCESS:
        case event_code::SYNC_SUCCESS:
        case event_code::ITEM_CREATE_SUCCESS:
        case event_code::ITEM_UPDATE_SUCCESS:
        case event_code::ITEM_DELETE_SUCCESS:
        case event_code::ITEM_SOFT_DELETE_SUCCESS:
        case event_code::ITEM_RESTORE_SUCCESS:
        case event_code::ITEM_MOVE_SUCCESS:
        case event_code::ITEMS_MOVE_STARTED:
        case event_code::ITEMS_MOVE_SUCCESS:
        case event_code::ITEMS_MOVE_FAILURE:
        case event_code::ITEMS_DELETE_STARTED:
        case event_code::ITEMS_DELETE_SUCCESS:
        case event_code::ITEMS_DELETE_FAILURE:
        case event_code::ITEMS_SOFT_DELETE_STARTED:
        case event_code::ITEMS_SOFT_DELETE_SUCCESS:
        case event_code::ITEMS_SOFT_DELETE_FAILURE:
        case event_code::ITEMS_RESTORE_STARTED:
        case event_code::ITEMS_RESTORE_SUCCESS:
        case event_code::ITEMS_RESTORE_FAILURE:
        case event_code::ITEM_MAKE_AVAILABLE_OFFLINE_SUCCESS:
        case event_code::ITEM_MAKE_ONLINE_ONLY_SUCCESS:
            return true;
        default:
            return false;
        }
    }

    /** Local URL of the item's thumbnail, or an empty URL if it has not been downloaded. */
    QUrl thumbnailUrl(const amqhi::UUID& id)
    {
        CoreBase& core = QmlCore::instance()->getInstance();
        if (core.selected_user() == nullptr)
            return {};

        const QString path = QString::fromStdString(item_thumbnail_path(core, id).string());
        if (!QFileInfo::exists(path))
            return QUrl("");

        return QUrl::fromLocalFile(path);
    }

    /** An invalid color means "use the view's default folder color". */
    QColor folderColor(const amqhi::UUID& id)
    {
        const FolderMetadata& metadata = itemManager().folder_metadata_by_id(id);
        if (!metadata.background_color.has_value())
            return {};

        // TODO: Convert background_color to QColor once its bit layout (RGB / ARGB / RGBA) is decided.
        //       Until then every folder falls back to the view's default color.
        return {};
    }
}

QmlItemListModel::QmlItemListModel(QObject* parent)
    : QAbstractListModel(parent)
{
    auto& notifier = dynamic_cast<QmlNotifier&>(QmlCore::instance()->getInstance().notifier());

    // Pick the QML signal, not the INotifier::notify(std::int16_t) override.
    connect(&notifier, static_cast<void (QmlNotifier::*)(int)>(&QmlNotifier::notify), this,
            &QmlItemListModel::handleEvent);
    connect(&notifier, &QmlNotifier::notifyString, this, [this](const int code) { handleEvent(code); });
    connect(&notifier, &QmlNotifier::notifyJson, this, [this](const int code) { handleEvent(code); });

    auto& networkProvider = dynamic_cast<QtNetworkProvider&>(QmlCore::instance()->getInstance().network_provider());
    connect(&networkProvider, &QtNetworkProvider::downloadStarted, this, &QmlItemListModel::onDownloadStarted);
    connect(&networkProvider, &QtNetworkProvider::uploadStarted, this, &QmlItemListModel::onUploadStarted);
    connect(&networkProvider, &QtNetworkProvider::downloadProgress, this, &QmlItemListModel::onDownloadProgress);
    connect(&networkProvider, &QtNetworkProvider::uploadProgress, this, &QmlItemListModel::onUploadProgress);
    connect(&networkProvider, &QtNetworkProvider::downloadFinished, this, &QmlItemListModel::onDownloadFinished);
    connect(&networkProvider, &QtNetworkProvider::uploadFinished, this, &QmlItemListModel::onUploadFinished);
}

void QmlItemListModel::onDownloadStarted(amqhi::UUID, amqhi::UUID)
{

}

void QmlItemListModel::onUploadStarted(amqhi::UUID, amqhi::UUID)
{
}

void QmlItemListModel::onDownloadProgress(amqhi::UUID itemId, amqhi::UUID parentId, double fraction)
{
    setProgress(itemId, parentId, fraction);
}

void QmlItemListModel::onUploadProgress(amqhi::UUID itemId, amqhi::UUID parentId, double fraction)
{
    setProgress(itemId, parentId, fraction);
}

void QmlItemListModel::onDownloadFinished(amqhi::UUID itemId, amqhi::UUID parentId)
{
    clearProgress(itemId, parentId);
}

void QmlItemListModel::onUploadFinished(amqhi::UUID itemId, amqhi::UUID parentId)
{
    clearProgress(itemId, parentId);
}

void QmlItemListModel::setProgress(const amqhi::UUID& itemId, const amqhi::UUID& parentId, double fraction)
{
    m_progressMap[itemId] = fraction;
    notifyProgress(itemId, parentId);
}

void QmlItemListModel::clearProgress(const amqhi::UUID& itemId, const amqhi::UUID& parentId)
{
    m_progressMap.erase(itemId);
    notifyProgress(itemId, parentId);
}

void QmlItemListModel::notifyProgress(const amqhi::UUID& itemId, const amqhi::UUID& parentId)
{
    if (parentId != m_parentId)
        return;

    const std::vector<amqhi::UUID>& ids = itemManager().id_list_by_id(m_parentId);
    const auto it = std::find(ids.begin(), ids.end(), itemId);
    if (it == ids.end())
        return;

    const int row = static_cast<int>(std::distance(ids.begin(), it));
    emit dataChanged(index(row), index(row), {ProgressRole});
}

QUuid QmlItemListModel::parentId() const
{
    return toQUuid(m_parentId);
}

void QmlItemListModel::setParentId(const QUuid& parentId)
{
    // A null QUuid (also what an invalid string becomes) maps to special_folder::UNKNOWN, which has no rows.
    const amqhi::UUID newParentId = fromQUuid(parentId);
    if (newParentId == m_parentId)
        return;

    beginResetModel();
    m_parentId = newParentId;
    m_rowCount = currentRowCount();
    endResetModel();

    emit parentIdChanged();
}

int QmlItemListModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : m_rowCount;
}

QVariant QmlItemListModel::data(const QModelIndex& index, const int role) const
{
    if (!checkIndex(index, CheckIndexOption::IndexIsValid | CheckIndexOption::ParentIsInvalid))
        return {};

    ItemManagerBase& manager = itemManager();
    // The list can already be shorter than m_rowCount until the pending notification refreshes the model.
    const std::vector<amqhi::UUID>& ids = manager.id_list_by_id(m_parentId);
    const auto row = static_cast<std::size_t>(index.row());
    if (row >= ids.size())
        return {};

    const amqhi::UUID& id = ids[row];
    const Item& item = manager.item_by_id(id);
    const bool isFolder = item.type == item_type::FOLDER;

    switch (role)
    {
    case ItemIdRole:
        return toQUuid(id);
    case NameRole:
        return QString::fromStdString(item.name);
    case ItemTypeRole:
        return static_cast<int>(item.type);
    case ItemStatusRole:
        return static_cast<int>(item.status);
    case IconTypeRole:
        return static_cast<int>(item.icon_type);
    case ThumbnailSourceRole:
        return isFolder ? QUrl() : thumbnailUrl(id);
    case FolderColorRole:
        return isFolder ? folderColor(id) : QColor();
    case ProgressRole:
    {
        const auto progress = m_progressMap.find(id);
        return progress == m_progressMap.end() ? -1.0 : progress->second;
    }
    // TODO: Roles for the folder icon (FolderMetadata::icon_id, icon_color).
    default:
        return {};
    }
}

QHash<int, QByteArray> QmlItemListModel::roleNames() const
{
    return {
        {ItemIdRole, "itemId"},
        {NameRole, "name"},
        {ItemTypeRole, "type"},
        {ItemStatusRole, "status"},
        {IconTypeRole, "iconType"},
        {ThumbnailSourceRole, "thumbnailSource"},
        {FolderColorRole, "folderColor"},
        {ProgressRole, "progress"},
    };
}

void QmlItemListModel::handleEvent(const int code)
{
    if (code == event_code::ITEM_THUMBNAIL_DOWNLOAD_SUCCESS)
        refreshThumbnails();
    else if (affectsItemList(code))
        refreshRows();
}

void QmlItemListModel::refreshRows()
{
    const int newRowCount = currentRowCount();
    if (newRowCount == m_rowCount)
    {
        if (m_rowCount > 0)
            emit dataChanged(index(0), index(m_rowCount - 1));
        return;
    }

    beginResetModel();
    m_rowCount = newRowCount;
    endResetModel();
}

void QmlItemListModel::refreshThumbnails()
{
    // The event does not say which item's thumbnail arrived.
    if (m_rowCount > 0)
        emit dataChanged(index(0), index(m_rowCount - 1), {ThumbnailSourceRole});
}

int QmlItemListModel::currentRowCount() const
{
    if (m_parentId == special_folder::UNKNOWN)
        return 0;

    return static_cast<int>(itemManager().id_list_by_id(m_parentId).size());
}
