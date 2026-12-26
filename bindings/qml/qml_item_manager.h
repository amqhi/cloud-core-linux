#pragma once
#include <QList>
#include <QMetaObject>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QUuid>
#include <qqmlintegration.h>
#include <qtmetamacros.h>

#include "item_manager.h"

/// A QML wrapper for ItemManager.
/// Prefer thin wrappers that directly delegate to ItemManager,
/// but dedicated functions may be implemented here when an operation
/// requires substantial additional logic.
class QmlItemManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    /** parentId of QmlItemListModel for the home folder. */
    Q_PROPERTY(QUuid homeFolderId READ homeFolderId CONSTANT)
    /** parentId of QmlItemListModel for the trash folder. */
    Q_PROPERTY(QUuid trashFolderId READ trashFolderId CONSTANT)

public:
    [[nodiscard]] QUuid homeFolderId();
    [[nodiscard]] QUuid trashFolderId();

    // QmlItemManager-only methods below

    Q_INVOKABLE void handleFileClick(const QUuid& qItemId) const;

    /// Open an online-only file once its download URL has been successfully fetched.
    Q_INVOKABLE void openFileFromUrl(const QString& url);

    /// QmlItemManager-only method, separate from the create_file wrapper in ItemManager.
    /// Handles temporary file copying and item attribute configuration,
    /// which would otherwise be cumbersome to implement in QML.
    Q_INVOKABLE void createFile(const QUuid& parentId, const QUrl& selectedFile) const;

    Q_INVOKABLE void exportFile(const QUuid& itemId, const QUrl& selectedFile) const;

    // QmlItemManager-only methods above

    Q_INVOKABLE [[nodiscard]] QList<QUuid> idListById(const QUuid& parentId) const;
    Q_INVOKABLE [[nodiscard]] QVariantMap itemById(const QUuid& id) const;
    Q_INVOKABLE [[nodiscard]] QString itemOfflineFilePathById(const QUuid& id) const;
    Q_INVOKABLE [[nodiscard]] QVariantMap fileMetadataById(const QUuid& id) const;
    Q_INVOKABLE [[nodiscard]] QVariantMap folderMetadataById(const QUuid& id) const;
    Q_INVOKABLE [[nodiscard]] int folderViewModeById(const QUuid& id) const;
    Q_INVOKABLE [[nodiscard]] int folderSortOptionById(const QUuid& id) const;
    Q_INVOKABLE void saveFoldersViewState() const;
    Q_INVOKABLE void clear() const;
    Q_INVOKABLE void initialize() const;
    Q_INVOKABLE void sync() const;
    // Start a refresh for each item type. Each task increments completed_task_count when it finishes.
    // Once the target count is reached, metadata refresh is done and file thumbnails are downloaded next.
    Q_INVOKABLE void refresh() const;
    Q_INVOKABLE void sortItems(int option, const QUuid& parentId) const;
    Q_INVOKABLE void sortItems(const QUuid& parentId) const;
    Q_INVOKABLE void createFile(const QVariantMap& itemAttributes, const QString& tmpFilePath) const;
    Q_INVOKABLE void createFolder(const QVariantMap& itemAttributes) const;
    Q_INVOKABLE void updateItem(const QUuid& id, const QVariantMap& itemAttributes) const;
    Q_INVOKABLE void moveItem(const QUuid& id, const QUuid& parentId) const;
    Q_INVOKABLE void moveItems(const QList<QUuid>& ids, const QUuid& parentId, const QUuid& oldParentId) const;
    Q_INVOKABLE void renameItem(const QUuid& id, const QString& name) const;
    Q_INVOKABLE void softDeleteItem(const QUuid& id) const;
    Q_INVOKABLE void softDeleteItems(const QList<QUuid>& ids, const QUuid& oldParentId) const;
    Q_INVOKABLE void restoreItem(const QUuid& id) const;
    Q_INVOKABLE void restoreItems(const QList<QUuid>& ids, const QUuid& oldParentId) const;
    Q_INVOKABLE void deleteItem(const QUuid& id) const;
    Q_INVOKABLE void deleteItems(const QList<QUuid>& ids) const;
    Q_INVOKABLE void downloadThumbnail(const QUuid& id) const;
    Q_INVOKABLE void makeItemAvailableOffline(const QUuid& id) const;
    Q_INVOKABLE void makeItemOnlineOnly(const QUuid& id) const;
    Q_INVOKABLE void downloadItem(const QUuid& id, const QString& filePath) const;
    Q_INVOKABLE void fetchFileDownloadUrl(const QUuid& id) const;

private:
    [[nodiscard]] ItemManager& itemManager() const;
};
