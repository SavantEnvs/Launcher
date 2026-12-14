// Mod metadata extraction (launcher/minecraft/mod/tasks/LocalModParseTask.cpp) from a mod jar the user
// drops into an instance: libarchive zip walk, fabric/quilt JSON, Forge mods.toml (toml++), mcmod.info,
// litemod and NilLoader (qdcss) metadata, and the icon PNG. The input is written as x.jar.
#include "fuzz_common.h"
#include "minecraft/mod/Mod.h"
#include "minecraft/mod/tasks/LocalModParseTask.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QString path = fuzz::freshDir() + "/x.jar";
    if (!fuzz::writeFile(path, data, size))
        return 0;
    Mod mod{ QFileInfo(path) };
    ModUtils::process(mod, ModUtils::ProcessingLevel::Full);
    (void)mod.name();
    (void)mod.version();
    return 0;
}
