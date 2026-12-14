// Game/component version JSON (launcher/minecraft/MojangVersionFormat.cpp, OneSixVersionFormat.cpp):
// libraries, rules, downloads, jar mods and agents, as read from version manifests, meta components and
// instance patches. Each parse is serialized back to JSON.
#include <QJsonDocument>
#include "Exception.h"
#include "fuzz_common.h"
#include "minecraft/MojangVersionFormat.h"
#include "minecraft/OneSixVersionFormat.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QJsonDocument doc =
        QJsonDocument::fromJson(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));
    if (doc.isNull())
        return 0;
    try {
        auto f = MojangVersionFormat::versionFileFromJson(doc, "fuzz.json");
        if (f)
            (void)MojangVersionFormat::versionFileToJson(f);
    } catch (const Exception&) {
    }
    try {
        auto f = OneSixVersionFormat::versionFileFromJson(doc, "fuzz.json", false);
        if (f)
            (void)OneSixVersionFormat::versionFileToJson(f);
    } catch (const Exception&) {
    }
    return 0;
}
