// CurseForge API replies (launcher/modplatform/flame/FlameModIndex.cpp): mod and file JSON incl. the
// dependency lists touched by abfd1a42 (loadBody is left out: it fetches the description over the network).
// Objects go to the pack/version loaders, arrays to the
// version-list loader.
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include "Exception.h"
#include "fuzz_common.h"
#include "modplatform/flame/FlameModIndex.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QJsonDocument doc =
        QJsonDocument::fromJson(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));
    try {
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            ModPlatform::IndexedPack pack;
            FlameMod::loadIndexedPack(pack, obj);
            FlameMod::loadURLs(pack, obj);
            (void)FlameMod::loadIndexedPackVersion(obj);
        } else if (doc.isArray()) {
            QJsonArray arr = doc.array();
            ModPlatform::IndexedPack pack;
            FlameMod::loadIndexedPackVersions(pack, arr);
        }
    } catch (const Exception&) {
    }
    return 0;
}
