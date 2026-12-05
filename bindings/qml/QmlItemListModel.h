#pragma once

#include <QAbstractListModel>
#include <QUuid>
#include <qqmlintegration.h>
#include <unordered_map>

#include "uuid.h"

/**
 * Read-only list model of the items under one parent folder.
 *
 * It does not copy any item data. Every data() call reads the item straight from the core's ItemManager,
 * using the sorted id list of m_parentId as the row order.
 *
 * All access must happen on the GUI thread, because the core's containers are not thread-safe.
 *
 * The roles are the contract with shared-ui's ItemsGridView, so keep the role names in sync with it.
 */
class QmlItemListModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT

    /** Parent folder. Use QmlItemManager's homeFolderId / trashFolderId for special folders. */
    Q_PROPERTY(QUuid parentId READ parentId WRITE setParentId NOTIFY parentIdChanged FINAL)

public:
    enum Role {
        ItemIdRole = Qt::UserRole + 1,
        NameRole,
        ItemTypeRole,
        ItemStatusRole,
        IconTypeRole,
        ThumbnailSourceRole,
        FolderColorRole,
        ProgressRole,
    };

    explicit QmlItemListModel(QObject* parent = nullptr);

    [[nodiscard]] QUuid parentId() const;
    void setParentId(const QUuid& parentId);

    [[nodiscard]] int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

signals:
    void parentIdChanged();

private:
    void handleEvent(int code);

    /**
     * The core mutates its lists without telling us which rows changed, so the model only learns the new state
     * from notifier events.
     * - Same row count: emit dataChanged for every row. The view keeps its scroll position.
     * - Different row count: reset the model. The view goes back to the top.
     * TODO: Preserve the scroll position on row count changes. It needs row-level change hooks in ItemManagerBase.
     */
    void refreshRows();

    /** Notifies that thumbnail files may have appeared on disk. */
    void refreshThumbnails();

    [[nodiscard]] int currentRowCount() const;

    void onDownloadStarted(amqhi::UUID itemId, amqhi::UUID parentId);
    void onUploadStarted(amqhi::UUID itemId, amqhi::UUID parentId);
    void onDownloadProgress(amqhi::UUID itemId, amqhi::UUID parentId, double fraction);
    void onUploadProgress(amqhi::UUID itemId, amqhi::UUID parentId, double fraction);
    void onDownloadFinished(amqhi::UUID itemId, amqhi::UUID parentId);
    void onUploadFinished(amqhi::UUID itemId, amqhi::UUID parentId);

    void setProgress(const amqhi::UUID& itemId, const amqhi::UUID& parentId, double fraction);
    void clearProgress(const amqhi::UUID& itemId, const amqhi::UUID& parentId);
    void notifyProgress(const amqhi::UUID& itemId, const amqhi::UUID& parentId);

    /** Latest transfer fraction by item id. Absent means the role is -1. */
    std::unordered_map<amqhi::UUID, double> m_progressMap;

    amqhi::UUID m_parentId = special_folder::UNKNOWN;
    /** rowCount() is cached so views never see a count that differs from the last notification we sent. */
    int m_rowCount = 0;
};
