// Minecraft server status ping (launcher/ui/pages/instance/McClient.cpp): the reply of any server the user
// adds to an instance. A QTcpServer on 127.0.0.1 answers each connection with the fuzz input and closes it;
// McClient::getStatusData() runs in a local event loop until it emits finished() (on success, on a parse
// failure, or on the socket error the close produces).
// State kept across inputs on purpose: the QGuiApplication and the listening server (read-only: it only
// stores the payload of the current input). The client and its socket are created anew for every input.
#include <QByteArray>
#include <QEventLoop>
#include <QHostAddress>
#include <QTcpServer>
#include <QTcpSocket>
#include "fuzz_common.h"
#include "ui/pages/instance/McClient.h"

static QTcpServer* g_server = nullptr;
static QByteArray g_payload;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
    fuzz::initApp();
    g_server = new QTcpServer();
    if (!g_server->listen(QHostAddress::LocalHost, 0))
        __builtin_trap();
    QObject::connect(g_server, &QTcpServer::newConnection, [] {
        while (QTcpSocket* s = g_server->nextPendingConnection()) {
            QObject::connect(s, &QTcpSocket::disconnected, s, &QObject::deleteLater);
            s->write(g_payload);
            s->disconnectFromHost();
        }
    });
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    g_payload = QByteArray(reinterpret_cast<const char*>(data), static_cast<qsizetype>(size));
    McClient client(nullptr, "localhost", "127.0.0.1", g_server->serverPort());
    QEventLoop loop;
    QObject::connect(&client, &McClient::finished, &loop, &QEventLoop::quit);
    client.getStatusData();
    loop.exec();
    return 0;
}
