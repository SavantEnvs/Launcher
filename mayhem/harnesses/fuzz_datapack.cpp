// Data/resource pack metadata (launcher/minecraft/mod/tasks/LocalDataPackParseTask.cpp): pack.mcmeta JSON
// with text components and pack.png. First byte 0 feeds the rest as pack.mcmeta; otherwise the rest is
// written as a pack zip and processed the way the launcher processes a dropped-in pack.
#include "fuzz_common.h"
#include "minecraft/mod/DataPack.h"
#include "minecraft/mod/tasks/LocalDataPackParseTask.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    const uint8_t mode = data[0] % 2;
    data++;
    size--;
    if (mode == 0) {
        DataPack pack;
        DataPackUtils::processMCMeta(&pack, QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)));
        return 0;
    }
    const QString path = fuzz::freshDir() + "/pack.zip";
    if (!fuzz::writeFile(path, data, size))
        return 0;
    DataPack pack{ QFileInfo(path) };
    DataPackUtils::process(&pack);
    DataPackUtils::validateResourcePack(QFileInfo(path));
    return 0;
}
