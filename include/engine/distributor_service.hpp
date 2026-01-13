#pragma once 
#include <thread>   
#include <atomic>
#include <unordered_map>
#include <zmq.hpp>
#include "../transport/ring_buffer.hpp"
#include "../core/tick.hpp"


class Distributor{
    public:
        Distributor(RingBuffer<Tick> &raw, RingBuffer<Tick> &chart, RingBuffer<Tick> &ml);
        

        void start();
        void stop();
    private:
        void run();
        RingBuffer<Tick> &raw_buffer;
        RingBuffer<Tick> &chart_buffer;
        RingBuffer<Tick> &ml_buffer;
        
        std::thread worker;
        std::atomic<bool> running{false};

};