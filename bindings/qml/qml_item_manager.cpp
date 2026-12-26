#include "qml_item_manager.h"

#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

#include "qml_core.h"
#include "qt_file_metadata.h"
#include "qt_folder_metadata.h"
#include "qt_item.h"
#include "qt_item_attributes.h"
#include "qt_uuid.h"

#include <vector>

#include "async_executor.h"
#include "qt_file_utils.h"

namespace
{
std::vector<amqhi::UUID> fromQUuidList(const QList<QUuid>& ids)
{
    std::vector<amqhi::UUID> result;
    result.reserve(static_cast<std::size_t>(ids.size()));
    for (const QUuid& id : ids)
        result.push_back(fromQUuid(id));
    return result;
}
}

ItemManager& QmlItemManager::itemManager() const
{
    return dynamic_cast<ItemManager&>(dynamic_cast<QmlCore*>(parent())->getInstance().item_manager());
}

QUuid QmlItemManager::homeFolderId()
{
    return toQUuid(special_folder::HOME);
}

QUuid QmlItemManager::trashFolderId()
{
    return toQUuid(special_folder::TRASH);
}

void QmlItemManager::handleFileClick(const QUuid& qItemId) const
{
    auto itemId = fromQUuid(qItemId);
    auto& item = itemManager().item_by_id(itemId);

    if (item.status == item_status::AVAILABLE_OFFLINE)
    {
        std::string filePathStd = itemManager().item_offline_file_path_by_id(itemId);
        QString filePath = QString::fromStdString(filePathStd);
        if (!QFileInfo::exists(filePath)) {
            return;
        }

        const QUrl fileUrl = QUrl::fromLocalFile(filePath);
        QDesktopServices::openUrl(fileUrl);
    }
    else
    {
        // Fetch the download URL for an online-only file.
        // QML handles opening the file when the URL is successfully fetched.
        itemManager().fetch_file_download_url(itemId);
    }
}

void QmlItemManager::openFileFromUrl(const QString& url)
{
    const QUrl qUrl(url);
    QDesktopServices::openUrl(qUrl);
}

void QmlItemManager::createFile(const QUuid& parentId, const QUrl& selectedFile) const
{
    QString localPath = selectedFile.toLocalFile();
    // QString tempPath = QtFileUtils::copyFileToTemp(localPath);
    // const QString name = QFileInfo(localPath).fileName();
    // ItemAttributes itemAttributes;
    // itemAttributes.name = name.toStdString();
    // itemAttributes.parent_id = fromQUuid(parentId);
    //
    // itemManager().create_file(itemAttributes, tempPath.toStdString());

    AsyncExecutor::instance().execute([this, localPath, parentId]()
  {
      QString tempPath = QtFileUtils::copyFileToTemp(localPath);
  const QString name = QFileInfo(localPath).fileName();
  ItemAttributes itemAttributes;
  itemAttributes.name = name.toStdString();
  itemAttributes.parent_id = fromQUuid(parentId);

      std::string tempPathStd = tempPath.toStdString();

      post_to_main([this, itemAttributes, tempPathStd]()
      {
          itemManager().create_file(itemAttributes, tempPathStd);
      });
  });
}

void QmlItemManager::exportFile(const QUuid& itemId, const QUrl& selectedFile) const
{
    itemManager().download_item(fromQUuid(itemId), selectedFile.toLocalFile().toStdString());
}

QList<QUuid> QmlItemManager::idListById(const QUuid& parentId) const
{
    const std::vector<amqhi::UUID>& ids = itemManager().id_list_by_id(fromQUuid(parentId));
    QList<QUuid> result;
    result.reserve(static_cast<qsizetype>(ids.size()));
    for (const amqhi::UUID& id : ids)
        result.push_back(toQUuid(id));
    return result;
}

QVariantMap QmlItemManager::itemById(const QUuid& id) const
{
    return itemToQVariantMap(itemManager().item_by_id(fromQUuid(id)));
}

QString QmlItemManager::itemOfflineFilePathById(const QUuid& id) const
{
    return QString::fromStdString(itemManager().item_offline_file_path_by_id(fromQUuid(id)));
}

QVariantMap QmlItemManager::fileMetadataById(const QUuid& id) const
{
    return fileMetadataToQVariantMap(itemManager().file_metadata_by_id(fromQUuid(id)));
}

QVariantMap QmlItemManager::folderMetadataById(const QUuid& id) const
{
    return folderMetadataToQVariantMap(itemManager().folder_metadata_by_id(fromQUuid(id)));
}

int QmlItemManager::folderViewModeById(const QUuid& id) const
{
    return itemManager().folder_view_mode_by_id(fromQUuid(id));
}

int QmlItemManager::folderSortOptionById(const QUuid& id) const
{
    return itemManager().folder_sort_option_by_id(fromQUuid(id));
}

void QmlItemManager::saveFoldersViewState() const
{
    itemManager().save_folders_view_state();
}

void QmlItemManager::clear() const
{
    itemManager().clear();
}

void QmlItemManager::initialize() const
{
    itemManager().initialize();
}

void QmlItemManager::sync() const
{
    itemManager().sync();
}

void QmlItemManager::refresh() const
{
    itemManager().refresh();
}

void QmlItemManager::sortItems(int option, const QUuid& parentId) const
{
    itemManager().sort_items(static_cast<char>(option), fromQUuid(parentId));
}

void QmlItemManager::sortItems(const QUuid& parentId) const
{
    itemManager().sort_items(fromQUuid(parentId));
}

void QmlItemManager::createFile(const QVariantMap& itemAttributes, const QString& tmpFilePath) const
{
    itemManager().create_file(itemAttributesFromQVariantMap(itemAttributes), tmpFilePath.toStdString());
}

void QmlItemManager::createFolder(const QVariantMap& itemAttributes) const
{
    itemManager().create_folder(itemAttributesFromQVariantMap(itemAttributes));
}

void QmlItemManager::updateItem(const QUuid& id, const QVariantMap& itemAttributes) const
{
    itemManager().update_item(fromQUuid(id), itemAttributesFromQVariantMap(itemAttributes));
}

void QmlItemManager::moveItem(const QUuid& id, const QUuid& parentId) const
{
    itemManager().move_item(fromQUuid(id), fromQUuid(parentId));
}

void QmlItemManager::moveItems(const QList<QUuid>& ids, const QUuid& parentId, const QUuid& oldParentId) const
{
    itemManager().move_items(fromQUuidList(ids), fromQUuid(parentId), fromQUuid(oldParentId));
}

void QmlItemManager::renameItem(const QUuid& id, const QString& name) const
{
    itemManager().rename_item(fromQUuid(id), name.toStdString());
}

void QmlItemManager::softDeleteItem(const QUuid& id) const
{
    itemManager().soft_delete_item(fromQUuid(id));
}

void QmlItemManager::softDeleteItems(const QList<QUuid>& ids, const QUuid& oldParentId) const
{
    itemManager().soft_delete_items(fromQUuidList(ids), fromQUuid(oldParentId));
}

void QmlItemManager::restoreItem(const QUuid& id) const
{
    itemManager().restore_item(fromQUuid(id));
}

void QmlItemManager::restoreItems(const QList<QUuid>& ids, const QUuid& oldParentId) const
{
    itemManager().restore_items(fromQUuidList(ids), fromQUuid(oldParentId));
}

void QmlItemManager::deleteItem(const QUuid& id) const
{
    itemManager().delete_item(fromQUuid(id));
}

void QmlItemManager::deleteItems(const QList<QUuid>& ids) const
{
    itemManager().delete_items(fromQUuidList(ids));
}

void QmlItemManager::downloadThumbnail(const QUuid& id) const
{
    itemManager().download_thumbnail(fromQUuid(id));
}

void QmlItemManager::makeItemAvailableOffline(const QUuid& id) const
{
    itemManager().make_item_available_offline(fromQUuid(id));
}

void QmlItemManager::makeItemOnlineOnly(const QUuid& id) const
{
    itemManager().make_item_online_only(fromQUuid(id));
}

void QmlItemManager::downloadItem(const QUuid& id, const QString& filePath) const
{
    itemManager().download_item(fromQUuid(id), filePath.toStdString());
}

void QmlItemManager::fetchFileDownloadUrl(const QUuid& id) const
{
    itemManager().fetch_file_download_url(fromQUuid(id));
}
