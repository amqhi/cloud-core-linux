#pragma once

#include <qjsengine.h>
#include <QObject>
#include <qqmlengine.h>
#include <qqmlintegration.h>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include "core.h"
#include "qml_cached_state.h"
#include "qml_item_manager.h"
#include "qml_settings.h"

class QmlCore : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit QmlCore(std::unique_ptr<Core> core, QObject* parent = nullptr);

    static QmlCore* create(QQmlEngine*, QJSEngine*);

    /** For C++ types created by QML (e.g. models) that need the core. */
    static QmlCore* instance() { return s_instance; }

    [[nodiscard]] Core& getInstance() const;
    [[nodiscard]] QmlItemManager* itemManager() const { return m_itemManager; }
    Q_PROPERTY(QmlItemManager* itemManager READ itemManager CONSTANT)

    [[nodiscard]] QmlSettings* settings() const { return m_settings; }
    Q_PROPERTY(QmlSettings* settings READ settings CONSTANT)

    [[nodiscard]] QmlCachedState* cachedState() const { return m_cachedState; }
    Q_PROPERTY(QmlCachedState* cachedState READ cachedState CONSTANT)

    Q_INVOKABLE void addUser() const;
    Q_INVOKABLE void switchUser(int localId) const;
    Q_INVOKABLE void handleLogin(const QString& email, const QString& password) const;
    Q_INVOKABLE void handleLogin(const QString& instanceUrl, const QString& email, const QString& password) const;
    Q_INVOKABLE void handleRegister(const QString& email, const QString& password, const QString& name) const;
    Q_INVOKABLE void handleRegister(
        const QString& instanceUrl,
        const QString& email,
        const QString& password,
        const QString& name) const;
    Q_INVOKABLE void handleLogout() const;
    Q_INVOKABLE void fetchUserInfo() const;
    Q_INVOKABLE void exchangeGoogleToken(const QString& idToken) const;
    Q_INVOKABLE void onSuspend() const;
    Q_INVOKABLE void onResume() const;
    Q_INVOKABLE void onNetworkReconnect() const;
    Q_INVOKABLE void refresh() const;
    Q_INVOKABLE [[nodiscard]] QVariantList users() const;
    Q_INVOKABLE [[nodiscard]] QVariantList unselectedUsers() const;
    Q_INVOKABLE [[nodiscard]] QVariantMap selectedUser() const;

private:
    static QmlCore* s_instance;
    std::unique_ptr<Core> m_core;
    QmlItemManager* m_itemManager = nullptr;
    QmlSettings* m_settings = nullptr;
    QmlCachedState* m_cachedState = nullptr;
};
