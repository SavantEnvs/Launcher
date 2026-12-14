// Shared setup for the Launcher harnesses.
// State kept across inputs on purpose: one QGuiApplication (offscreen platform, needed by the parsers that
// decode icons into QPixmap) and one scratch directory under $TMPDIR. Each input's files are removed
// before the next input runs, so each result depends only on that input.
#pragma once
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QString>
#include <QTemporaryDir>
#include <cstddef>
#include <cstdint>

namespace fuzz {

inline void initApp()
{
    static int argc = 1;
    static char arg0[] = "fuzz";
    static char* argv[] = { arg0, nullptr };
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");
    static QGuiApplication* app = new QGuiApplication(argc, argv);
    (void)app;
    qInstallMessageHandler([](QtMsgType, const QMessageLogContext&, const QString&) {});
}

// A fresh, empty per-input directory inside one per-process scratch dir.
inline QString freshDir()
{
    static QTemporaryDir* root = new QTemporaryDir(QDir::tempPath() + "/launcher-fuzz-XXXXXX");
    QDir d(root->path() + "/in");
    d.removeRecursively();
    QDir(root->path()).mkpath("in");
    return d.path();
}

inline bool writeFile(const QString& path, const uint8_t* data, size_t size)
{
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly))
        return false;
    f.write(reinterpret_cast<const char*>(data), static_cast<qint64>(size));
    return true;
}

}  // namespace fuzz
