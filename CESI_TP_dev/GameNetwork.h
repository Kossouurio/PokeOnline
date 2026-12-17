#pragma once

#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

class GameNetwork
{
public:
    GameNetwork();
    ~GameNetwork();

    GameNetwork(const GameNetwork&) = delete;
    GameNetwork& operator=(const GameNetwork&) = delete;

    bool Host(unsigned short port);
    bool Connect(const std::string& address, unsigned short port);
    bool SendLine(const std::string& message);
    bool ReceiveLine(std::string& message);
    void Close();

private:
    bool InitializeWinsock();

    SOCKET mSocket;
    SOCKET mListenSocket;
    bool mWinsockStarted;
    std::string mReceiveBuffer;
};
