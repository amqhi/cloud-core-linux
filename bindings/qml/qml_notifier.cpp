
#include "qml_notifier.h"

#include <QMetaObject>

#include "qml_core.h"
#include "qt_json.h"

QmlNotifier::QmlNotifier(QObject* parent)
    : QObject(parent)
{
}

void QmlNotifier::registerToQmlContext(QQmlContext* context)
{
    context->setContextProperty(
        "notifier",
        this
    );
}

void QmlNotifier::notify(std::int16_t code)
{
    const int event_code = code;
    QMetaObject::invokeMethod(
        this,
        [this, event_code] {
            emit notify(event_code);
        },
        Qt::QueuedConnection);
}

void QmlNotifier::notify(std::int16_t code, const std::string& data)
{
    const int event_code = code;
    const QString payload = QString::fromStdString(data);
    QMetaObject::invokeMethod(
        this,
        [this, event_code, payload] {
            emit notifyString(event_code, payload);
        },
        Qt::QueuedConnection);
}

void QmlNotifier::notify(std::int16_t code, const nlohmann::json& data)
{
    const int event_code = code;
    const QVariantMap payload = jsonToVariantMap(data);
    QMetaObject::invokeMethod(
        this,
        [this, event_code, payload] {
            emit notifyJson(event_code, payload);
        },
        Qt::QueuedConnection);
}
