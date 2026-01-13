#pragma once
#include <thread>
#include <atomic>
#include <unordered_map>
#include <zmq.hpp>

#include "../core/tick.hpp"
#include "../transport/ring_buffer.hpp"

struct ChartState{
    double last_price = 0.0;
    uint64_t last_ts = 0;
};

class ChartService {
    public:
        ChartService(RingBuffer<Tick> &rb);

        void start();
        void stop();

    private:
        void run();
        RingBuffer<Tick> &chart_buffer;
        std::thread worker;
        std::atomic<bool> running{false};

        std::unordered_map<int, ChartState> charts;
        zmq::context_t context{1};
        zmq::socket_t publisher{context, ZMQ_PUB};
};