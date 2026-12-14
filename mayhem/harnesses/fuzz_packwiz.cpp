// Packwiz .pw.toml metadata parsing (launcher/modplatform/packwiz/Packwiz.cpp), the file the launcher reads
// for every mod in an instance's .index folder (reaches the mcVersions sort fixed in 3967fde4).
#include <QDir>
#include "fuzz_common.h"
#include "modplatform/packwiz/Packwiz.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QString dir = fuzz::freshDir();
    if (!fuzz::writeFile(dir + "/fuzz.pw.toml", data, size))
        return 0;
    auto mod = Packwiz::V1::getIndexForMod(QDir(dir), QString("fuzz"));
    if (mod.isValid()) {
        (void)mod.version();
        (void)mod.mod_id();
    }
    return 0;
}
