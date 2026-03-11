#pragma once
#include <string>

class IWebSocketSession
{
public:
    virtual ~IWebSocketSession() = default;

    virtual void connect(const std::string &host,
                         const std::string &port,
                         const std::string &target) = 0;

    virtual void read(std::string &out) = 0;

    virtual void close() = 0;
};