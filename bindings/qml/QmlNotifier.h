
#pragma once

#include <QObject>
#include <QQmlContext>
#include <QString>

#include "notifier.h"

class QmlNotifier : public QObject, public INotifier
{
    Q_OBJECT

public:
    explicit QmlNotifier(QObject* parent = nullptr);
    void registerToQmlContext(QQmlContext *context);

    void notify(std::int16_t code) override;
    void notify(std::int16_t code, const std::string& data) override;
    void notify(std::int16_t code, const nlohmann::json& data) override;

    signals:
        void notify(int code);
        void notifyString(int code, const QString& data);
        void notifyJson(int code, const QVariantMap& jsonData);
};

