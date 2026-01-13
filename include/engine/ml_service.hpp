#pragma once
#include "../transport/ring_buffer.hpp"
#include "../core/tick.hpp"
#include <thread>
#include <zmq.hpp>
#include <sstream>


class MLService {
    public:
        MLService(RingBuffer<Tick> &rb);

        void start();
        void stop();
    
    private:
        void run();
        RingBuffer<Tick> &ml_buffer;
        std::thread worker;
        std::atomic<bool> running{false};
        zmq::context_t context{1};
        zmq::socket_t publisher{context, ZMQ_PUB};
};