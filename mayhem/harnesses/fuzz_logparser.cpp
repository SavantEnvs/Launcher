// Game log parsing (launcher/logs/LogParser.cpp): log4j XML events and plain-line level guessing, the
// non-UI code the log pages run over a game's output and log files (empty lines included).
#include <QString>
#include "fuzz_common.h"
#include "logs/LogParser.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) { fuzz::initApp(); return 0; }

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const QString text = QString::fromUtf8(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size));
    LogParser parser;
    MessageLevel level = MessageLevel::Unknown;
    for (const QString& line : text.split('\n')) {
        level = LogParser::guessLevel(line, level);
        parser.appendLine(line);
        (void)parser.parseAvailable();
        if (parser.getError())
            break;
    }
    return 0;
}
