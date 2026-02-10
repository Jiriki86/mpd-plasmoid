#include "mpdplugin.h"
#include "mpditem.h"
#include "albumartitem.h"

void MPDPlugin::registerTypes(const char *uri)
{
    Q_ASSERT(QLatin1String(uri) == QLatin1String("com.github.jiriki.mpdclient"));
    qmlRegisterType<MPDItem>(uri, 1, 0, "MPDItem");
    qmlRegisterType<AlbumArtImage>(uri, 1, 0, "AlbumArtImage");
}
