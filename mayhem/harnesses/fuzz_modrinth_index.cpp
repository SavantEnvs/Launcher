// Modrinth API replies (launcher/modplatform/modrinth/ModrinthPackIndex.cpp): project and version JSON,
// dependencies and loaders, as loaded for search, install and update checks.
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include "Exception.h"
#include "fuzz_common.h"
#include "modplatform/modrinth/ModrinthPackIndex.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QJsonDocument doc =
        QJsonDocument::fromJson(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));
    QList<QJsonObject> objs;
    if (doc.isObject())
        objs.append(doc.object());
    else if (doc.isArray())
        for (const auto& v : doc.array())
            if (v.isObject())
                objs.append(v.toObject());
    for (QJsonObject obj : objs) {
        try {
            ModPlatform::IndexedPack pack;
            Modrinth::loadIndexedPack(pack, obj);
            Modrinth::loadExtraPackData(pack, obj);
        } catch (const Exception&) {
        }
        try {
            auto v = Modrinth::loadIndexedPackVersion(obj);
            (void)v;
        } catch (const Exception&) {
        }
    }
    return 0;
}
