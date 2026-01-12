#pragma once
#include <thread>
#include <atomic>
#include "../core/tick.hpp"
#include "../transport/ring_buffer.hpp"

class TrueDataClient {
public:
    TrueDataClient(RingBuffer<Tick>& rb);

    void start();
    void stop();

private:
    void io_loop();

    RingBuffer<Tick>& ring_buffer;
    std::thread io_thread;
    std::atomic<bool> running{false};
};
