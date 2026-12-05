#pragma once
#include <QMetaObject>
#include <QObject>
#include <qqmlintegration.h>
#include <qtmetamacros.h>

#include "settings.h"


class QmlSettings : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:

    Q_INVOKABLE QString instanceUrl() const;

private:
    [[nodiscard]] Settings& settings() const;
};
