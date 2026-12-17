#include "GameNetwork.h"

#include <string>

#pragma comment(lib, "ws2_32.lib")

GameNetwork::GameNetwork()
    : mSocket(INVALID_SOCKET), mListenSocket(INVALID_SOCKET), mWinsockStarted(false)
{
}

GameNetwork::~GameNetwork()
{
    Close();
}

bool GameNetwork::InitializeWinsock()
{
    if (mWinsockStarted) return true;

    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return false;
    mWinsockStarted = true;
    return true;
}

bool GameNetwork::Host(unsigned short port)
{
    if (!InitializeWinsock()) return false;

    mListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (mListenSocket == INVALID_SOCKET) return false;

    BOOL reuseAddress = TRUE;
    setsockopt(mListenSocket, SOL_SOCKET, SO_REUSEADDR,
        reinterpret_cast<const char*>(&reuseAddress), sizeof(reuseAddress));

    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(port);

    if (bind(mListenSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR ||
        listen(mListenSocket, 1) == SOCKET_ERROR)
    {
        Close();
        return false;
    }

    mSocket = accept(mListenSocket, nullptr, nullptr);
    closesocket(mListenSocket);
    mListenSocket = INVALID_SOCKET;
    if (mSocket == INVALID_SOCKET)
    {
        Close();
        return false;
    }

    return true;
}

bool GameNetwork::Connect(const std::string& address, unsigned short port)
{
    if (!InitializeWinsock()) return false;

    addrinfo hints = {};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    addrinfo* results = nullptr;
    const std::string service = std::to_string(port);
    if (getaddrinfo(address.c_str(), service.c_str(), &hints, &results) != 0) return false;

    for (addrinfo* current = results; current != nullptr; current = current->ai_next)
    {
        mSocket = socket(current->ai_family, current->ai_socktype, current->ai_protocol);
        if (mSocket != INVALID_SOCKET &&
            connect(mSocket, current->ai_addr, static_cast<int>(current->ai_addrlen)) == 0)
        {
            break;
        }

        if (mSocket != INVALID_SOCKET)
        {
            closesocket(mSocket);
            mSocket = INVALID_SOCKET;
        }
    }

    freeaddrinfo(results);
    if (mSocket == INVALID_SOCKET) Close();
    return mSocket != INVALID_SOCKET;
}

bool GameNetwork::SendLine(const std::string& message)
{
    if (mSocket == INVALID_SOCKET || message.size() > 4096 ||
        message.find('\n') != std::string::npos || message.find('\r') != std::string::npos)
    {
        return false;
    }

    const std::string data = message + "\n";
    size_t sent = 0;
    while (sent < data.size())
    {
        int result = send(mSocket, data.data() + sent, static_cast<int>(data.size() - sent), 0);
        if (result <= 0) return false;
        sent += static_cast<size_t>(result);
    }
    return true;
}

bool GameNetwork::ReceiveLine(std::string& message)
{
    while (true)
    {
        size_t newline = mReceiveBuffer.find('\n');
        if (newline != std::string::npos)
        {
            message = mReceiveBuffer.substr(0, newline);
            mReceiveBuffer.erase(0, newline + 1);
            if (!message.empty() && message.back() == '\r') message.pop_back();
            return true;
        }

        if (mReceiveBuffer.size() >= 4096) return false;

        char buffer[512];
        int received = recv(mSocket, buffer, sizeof(buffer), 0);
        if (received <= 0) return false;
        mReceiveBuffer.append(buffer, static_cast<size_t>(received));
    }
}

void GameNetwork::Close()
{
    if (mSocket != INVALID_SOCKET)
    {
        shutdown(mSocket, SD_BOTH);
        closesocket(mSocket);
        mSocket = INVALID_SOCKET;
    }
    if (mListenSocket != INVALID_SOCKET)
    {
        closesocket(mListenSocket);
        mListenSocket = INVALID_SOCKET;
    }
    if (mWinsockStarted)
    {
        WSACleanup();
        mWinsockStarted = false;
    }
    mReceiveBuffer.clear();
}
