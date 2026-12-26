#include "qml_core.h"

#include "core.h"

QVariantMap userToQVariantMap(const User& user)
{
    QVariantMap map;
    map.insert(QStringLiteral("localId"), static_cast<int>(user.local_id));
    map.insert(QStringLiteral("name"), QString::fromStdString(user.name));
    map.insert(QStringLiteral("email"), QString::fromStdString(user.email));
    map.insert(QStringLiteral("avatarUrl"), QString::fromStdString(user.cached_picture_path));
    return map;
}

QmlCore* QmlCore::s_instance = nullptr;

QmlCore::QmlCore(std::unique_ptr<Core> core, QObject* parent) : QObject(parent), m_core(std::move(core))
{
    s_instance = this;
    m_itemManager = new QmlItemManager();
    m_itemManager->setParent(this);

    m_settings = new QmlSettings();
    m_settings->setParent(this);

    m_cachedState = new QmlCachedState();
    m_cachedState->setParent(this);
}

QmlCore* QmlCore::create(QQmlEngine*, QJSEngine*)
{
    QJSEngine::setObjectOwnership(s_instance, QJSEngine::CppOwnership);
    return s_instance;
}

Core& QmlCore::getInstance() const
{
    return *m_core;
}

void QmlCore::addUser() const
{
    m_core->add_user();
}

void QmlCore::switchUser(int localId) const
{
    m_core->switch_user(static_cast<char>(localId));
}

void QmlCore::handleLogin(const QString& email, const QString& password) const
{
    m_core->handle_login(email.toStdString(), password.toStdString());
}

void QmlCore::handleLogin(const QString& instanceUrl, const QString& email, const QString& password) const
{
    m_core->handle_login(instanceUrl.toStdString(), email.toStdString(), password.toStdString());
}

void QmlCore::handleRegister(const QString& email, const QString& password, const QString& name) const
{
    m_core->handle_register(email.toStdString(), password.toStdString(), name.toStdString());
}

void QmlCore::handleRegister(
    const QString& instanceUrl,
    const QString& email,
    const QString& password,
    const QString& name) const
{
    m_core->handle_register(
        instanceUrl.toStdString(),
        email.toStdString(),
        password.toStdString(),
        name.toStdString());
}

void QmlCore::handleLogout() const
{
    m_core->handle_logout();
}

void QmlCore::fetchUserInfo() const
{
    m_core->fetch_user_info();
}

void QmlCore::exchangeGoogleToken(const QString& idToken) const
{
    m_core->exchange_google_token(idToken.toStdString());
}

void QmlCore::onSuspend() const
{
    m_core->on_suspend();
}

void QmlCore::onResume() const
{
    m_core->on_resume();
}

void QmlCore::onNetworkReconnect() const
{
    m_core->on_network_reconnect();
}

void QmlCore::refresh() const
{
    m_core->item_manager().refresh();
}

QVariantList QmlCore::users() const
{
    QVariantList list;
    for (const User& user : m_core->users())
        list.push_back(userToQVariantMap(user));
    return list;
}

QVariantList QmlCore::unselectedUsers() const
{
    QVariantList list;
    for (const User& user : m_core->unselected_users())
        list.push_back(userToQVariantMap(user));
    return list;
}

QVariantMap QmlCore::selectedUser() const
{
    const User* user = m_core->selected_user();
    if (!user)
        return {};
    return userToQVariantMap(*user);
}
