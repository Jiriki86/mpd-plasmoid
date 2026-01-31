#include "mpdplugin.h"
#include "mpditem.h"

void MPDPlugin::registerTypes(const char *uri)
{
    Q_ASSERT(QLatin1String(uri) == QLatin1String("com.github.jiriki.mpdclient"));
    qmlRegisterType<MPDItem>(uri, 1, 0, "MPDItem");
}
