// Version(QString) parsing and ordering (launcher/Version.cpp), as used to sort game and mod versions.
// One version per line; every pair is compared and the list is sorted (reaches 5a0931d3's fix).
#include <QList>
#include <QString>
#include <algorithm>
#include "Version.h"
#include "fuzz_common.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QString text = QString::fromUtf8(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size));
    QList<Version> versions;
    for (const QString& line : text.split('\n')) {
        versions.append(Version(line));
        if (versions.size() >= 64)
            break;
    }
    for (const Version& a : versions)
        for (const Version& b : versions) {
            volatile bool r = (a < b) || (a == b) || (a > b);
            (void)r;
        }
    std::sort(versions.begin(), versions.end());
    for (const Version& v : versions)
        (void)v.toString();
    return 0;
}
