#include "QmlSettings.h"

#include "QmlCore.h"
#include "settings.h"

Settings& QmlSettings::settings() const
{
    return dynamic_cast<Settings&>(dynamic_cast<QmlCore*>(parent())->getInstance().settings());
}


QString QmlSettings::instanceUrl() const
{
    return QString::fromStdString(settings().instance_url());
}
