// Drag-and-drop resource identification and the remaining pack walkers
// (launcher/minecraft/mod/tasks/LocalResourceParse.cpp, LocalTexturePackParseTask.cpp,
// LocalShaderPackParseTask.cpp, LocalWorldSaveParseTask.cpp): pack.txt/pack.png, shader and world-save
// layout checks over a zip the user drops in.
#include "fuzz_common.h"
#include "minecraft/mod/ShaderPack.h"
#include "minecraft/mod/TexturePack.h"
#include "minecraft/mod/WorldSave.h"
#include "minecraft/mod/tasks/LocalResourceParse.h"
#include "minecraft/mod/tasks/LocalShaderPackParseTask.h"
#include "minecraft/mod/tasks/LocalTexturePackParseTask.h"
#include "minecraft/mod/tasks/LocalWorldSaveParseTask.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QString path = fuzz::freshDir() + "/x.zip";
    if (!fuzz::writeFile(path, data, size))
        return 0;
    const QFileInfo fi(path);
    (void)ResourceUtils::identify(fi);
    {
        TexturePack p{ fi };
        TexturePackUtils::process(p);
    }
    {
        ShaderPack p{ fi };
        ShaderPackUtils::process(p);
    }
    {
        WorldSave s{ fi };
        WorldSaveUtils::process(s);
    }
    return 0;
}
