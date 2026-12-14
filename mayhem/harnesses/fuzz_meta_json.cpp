// Meta server JSON (launcher/meta/JsonFormat.cpp): the index, version-list and version documents the
// launcher downloads to learn which game/loader versions exist. First byte selects the document kind.
#include <QJsonDocument>
#include <QJsonObject>
#include "Exception.h"
#include "fuzz_common.h"
#include "meta/Index.h"
#include "meta/JsonFormat.h"
#include "meta/Version.h"
#include "meta/VersionList.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    const QJsonDocument doc =
        QJsonDocument::fromJson(QByteArray(reinterpret_cast<const char*>(data + 1), static_cast<qsizetype>(size - 1)));
    if (!doc.isObject())
        return 0;
    const QJsonObject obj = doc.object();
    try {
        switch (data[0] % 3) {
            case 0: {
                Meta::Index index;
                Meta::parseIndex(obj, &index);
                break;
            }
            case 1: {
                Meta::VersionList list("net.minecraft");
                Meta::parseVersionList(obj, &list);
                break;
            }
            default: {
                Meta::Version v("net.minecraft", "1.0");
                Meta::parseVersion(obj, &v);
                break;
            }
        }
    } catch (const Exception&) {
    }
    return 0;
}
