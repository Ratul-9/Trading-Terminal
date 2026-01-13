#include "engine/chart_service.hpp"
#include <iostream>
#include <zmq.hpp>
#include <sstream>

ChartService::ChartService(RingBuffer<Tick> &chart)
    : chart_buffer(chart),
    context(1),
    publisher(context, ZMQ_PUB)
{
    publisher.bind("tcp://*:6000");
}

void ChartService::start(){
    running = true;
    worker = std::thread(&ChartService::run, this);
}

void ChartService::stop(){
    running = false;
    if(worker.joinable())
        worker.join();
}

void ChartService::run(){
    Tick t;
    uint64_t counter = 0;

    while(running){
        if(!chart_buffer.pop(t))
            continue;
        
        if (t.symbol_id != 100)
            continue;
        
        std::ostringstream oss;
        oss << t.symbol_id << "|"
            << t.last_price << "|"
            << t.timestamp_ns;

        std::string msg = oss.str();
        zmq::message_t zmq_msg(msg.begin(), msg.end());
        publisher.send(zmq_msg, zmq::send_flags::none);
    }
}