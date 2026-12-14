// Modpack platform manifests (launcher/modplatform/{flame,atlauncher,ftb,technic}): the JSON a user imports
// or a modpack platform serves. The first byte picks the loader; the rest is the document, handed over the
// way the real callers do it (Flame reads manifest.json from the staged pack; the others parse a reply with
// QJsonDocument::fromJson and pass on an object). Like those callers, only JSONValidationError is caught.
#include <QJsonDocument>
#include <QJsonObject>
#include "Json.h"
#include "fuzz_common.h"
#include "modplatform/atlauncher/ATLPackIndex.h"
#include "modplatform/atlauncher/ATLPackManifest.h"
#include "modplatform/flame/PackManifest.h"
#include "modplatform/ftb/FTBPackManifest.h"
#include "modplatform/technic/SolderPackManifest.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    const uint8_t which = data[0] % 7;
    data++;
    size--;
    try {
        if (which == 0) {
            // FlameInstanceCreationTask::updateInstance / createInstance
            const QString path = fuzz::freshDir() + "/manifest.json";
            if (!fuzz::writeFile(path, data, size))
                return 0;
            Flame::Manifest m;
            Flame::loadManifest(m, path);
            return 0;
        }
        const QJsonDocument doc =
            QJsonDocument::fromJson(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));
        // Every caller below returns early when the reply is not a JSON object (FTB via Json::requireObject).
        if (!doc.isObject())
            return 0;
        QJsonObject obj = doc.object();
        switch (which) {
            case 1: {  // AtlListModel::requestFinished
                ATLauncher::IndexedPack pack;
                ATLauncher::loadIndexedPack(pack, obj);
                break;
            }
            case 2: {  // ATLauncher::PackInstallTask::onDownloadSucceeded
                ATLauncher::PackVersion v;
                ATLauncher::loadVersion(v, obj);
                break;
            }
            case 3: {  // Ftb::ListModel::packRequestFinished
                FTB::Modpack pack;
                FTB::loadModpack(pack, obj);
                break;
            }
            case 4: {  // FTB::PackInstallTask::onManifestDownloadSucceeded
                FTB::Version v;
                FTB::loadVersion(v, obj);
                break;
            }
            case 5: {  // TechnicPage::metadataLoaded
                TechnicSolder::Pack pack;
                TechnicSolder::loadPack(pack, obj);
                break;
            }
            default: {  // SolderPackInstallTask::fileListSucceeded
                TechnicSolder::PackBuild build;
                TechnicSolder::loadPackBuild(build, obj);
                break;
            }
        }
    } catch (const JSONValidationError&) {
    }
    return 0;
}
