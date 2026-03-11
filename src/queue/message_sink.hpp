#pragma once
#include <string>

class IMessageSink
{
public:
    virtual ~IMessageSink() = default;
    virtual void push(std::string msg) = 0;
};