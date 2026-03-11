#pragma once
#include <chrono>

class IClock
{
public:
    virtual ~IClock() = default;

    virtual std::chrono::steady_clock::time_point now() const = 0;
};


class SystemClock : public IClock
{
public:
    std::chrono::steady_clock::time_point now() const override;
};