#pragma once

#include <atomic>

struct Metrics
{
    static inline std::atomic<uint64_t> rawQueueDrops{0};
    static inline std::atomic<uint64_t> tradeQueueDrops{0};
    static inline std::atomic<uint64_t> parseErrors{0};
};