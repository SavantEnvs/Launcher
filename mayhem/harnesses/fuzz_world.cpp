// World loading (launcher/minecraft/World.cpp): gzip + NBT level.dat via libnbtplusplus, from a world
// folder or a world zip the user imports. First byte 0: the rest is world/level.dat; otherwise the rest is
// a world zip.
#include "fuzz_common.h"
#include "minecraft/World.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    const uint8_t mode = data[0] % 2;
    data++;
    size--;
    const QString dir = fuzz::freshDir();
    QString target;
    if (mode == 0) {
        QDir(dir).mkpath("world");
        if (!fuzz::writeFile(dir + "/world/level.dat", data, size))
            return 0;
        target = dir + "/world";
    } else {
        target = dir + "/world.zip";
        if (!fuzz::writeFile(target, data, size))
            return 0;
    }
    World w{ QFileInfo(target) };
    if (w.isValid()) {
        (void)w.name();
        (void)w.seed();
        (void)w.lastPlayed();
    }
    return 0;
}
