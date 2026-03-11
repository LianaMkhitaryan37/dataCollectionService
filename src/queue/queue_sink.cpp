#include "queue_sink.hpp"
#include "queue_manager.hpp"
#include "../monitoring/metrics.hpp"

void QueueSink::push(std::string msg) {
    if(!QueueManager::instance().rawQueue().push(std::move(msg))){
        ++Metrics::rawQueueDrops;
    }
}