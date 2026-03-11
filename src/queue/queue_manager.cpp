#include "queue_manager.hpp"

QueueManager &QueueManager::instance()
{
    static QueueManager inst;
    return inst;
}

RawQueue &QueueManager::rawQueue()
{
    return _rawQueue;
}

TradeQueue &QueueManager::tradeQueue()
{
    return _tradeQueue;
}
