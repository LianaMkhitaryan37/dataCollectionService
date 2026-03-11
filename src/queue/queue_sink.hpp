#pragma once

#include "message_sink.hpp"

class QueueSink : public IMessageSink
{
public:
    void push(std::string msg) override;
};