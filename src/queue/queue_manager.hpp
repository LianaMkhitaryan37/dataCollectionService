#pragma once

#include <string>
#include <boost/lockfree/spsc_queue.hpp>

#include "../types/trade_event.hpp"

static constexpr size_t RAW_QUEUE_SIZE = 65536;
static constexpr size_t TRADE_QUEUE_SIZE = 65536;

using TradeQueue =
    boost::lockfree::spsc_queue<
        TradeEvent,
        boost::lockfree::capacity<TRADE_QUEUE_SIZE>>;

using RawQueue =
    boost::lockfree::spsc_queue<
        std::string,
        boost::lockfree::capacity<RAW_QUEUE_SIZE>>;

class QueueManager
{
public:
    static QueueManager& instance()
    {
        static QueueManager inst;
        return inst;
    }

    RawQueue& rawQueue()
    {
        return _rawQueue;
    }

    TradeQueue &tradeQueue()
    {
        return _tradeQueue;
    }

private:
    RawQueue _rawQueue;
    TradeQueue _tradeQueue;

    QueueManager() = default;

    QueueManager(const QueueManager &) = delete;
    QueueManager &operator=(const QueueManager &) = delete;
};