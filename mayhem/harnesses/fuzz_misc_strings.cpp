// Small string/JSON parsers that read downloaded or imported metadata: Maven coordinates
// (GradleSpecifier), Java version strings (JavaVersion), S3 timestamps (timeFromS3Time), NilLoader qdcss,
// the cmark markdown wrapper used for mod descriptions, and Java runtime metadata JSON (parseJavaMeta).
// First byte selects the parser; the rest is the text.
#include <QJsonDocument>
#include <QJsonObject>
#include "Exception.h"
#include "Markdown.h"
#include "fuzz_common.h"
#include "java/JavaMetadata.h"
#include "java/JavaVersion.h"
#include "minecraft/GradleSpecifier.h"
#include "minecraft/ParseUtils.h"
#include "qdcss.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    if (size < 1)
        return -1;
    const QByteArray bytes(reinterpret_cast<const char*>(data + 1), static_cast<qsizetype>(size - 1));
    const QString text = QString::fromUtf8(bytes);
    switch (data[0] % 6) {
        case 0: {
            GradleSpecifier g(text);
            if (g.valid()) {
                (void)g.serialize();
                (void)g.toPath();
            }
            break;
        }
        case 1: {
            JavaVersion a(text);
            JavaVersion b(QString("17.0.2+8"));
            volatile bool r = (a < b) || (a == b) || (b < a);
            (void)r;
            (void)a.toString();
            break;
        }
        case 2:
            (void)timeFromS3Time(text);
            break;
        case 3: {
            QDCSS css(text);
            (void)css.get("id");
            (void)css.get("version");
            break;
        }
        case 4:
            (void)markdownToHTML(text);
            break;
        default: {
            const QJsonDocument doc = QJsonDocument::fromJson(bytes);
            if (doc.isObject()) {
                try {
                    (void)Java::parseJavaMeta(doc.object());
                } catch (const Exception&) {
                }
            }
            break;
        }
    }
    return 0;
}
