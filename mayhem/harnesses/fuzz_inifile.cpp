// INI parsing (launcher/settings/INIFile.cpp): instance.cfg and the launcher's own config files, which
// arrive inside imported instances and modpacks. The parsed result is written back out and re-read.
#include "fuzz_common.h"
#include "settings/INIFile.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    INIFile f;
    f.loadFile(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));
    const QString out = fuzz::freshDir() + "/out.cfg";
    if (f.saveFile(out)) {
        INIFile g;
        g.loadFile(out);
    }
    return 0;
}
