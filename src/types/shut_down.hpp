#pragma once

#include <atomic>

class Shutdown
{
public:
    static bool requested()
    {
        return flag_.load(std::memory_order_relaxed);
    }

    static void signal()
    {
        flag_.store(true);
    }

private:
    static inline std::atomic<bool> flag_{false};
};