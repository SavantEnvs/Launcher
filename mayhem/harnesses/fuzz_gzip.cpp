// gzip decoding (launcher/GZip.cpp), used for .log.gz game logs and NBT level.dat files.
#include <QFile>
#include "GZip.h"
#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    QByteArray out;
    GZip::unzip(QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size)), out);
    const QString path = fuzz::freshDir() + "/latest.log.gz";
    if (!fuzz::writeFile(path, data, size))
        return 0;
    QFile f(path);
    if (f.open(QIODevice::ReadOnly))
        GZip::readGzFileByBlocks(&f, [](const QByteArray&) { return true; });
    return 0;
}
