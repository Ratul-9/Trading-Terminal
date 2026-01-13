#include "engine/ml_service.hpp"
#include <iostream>
#include <sstream>
#include <zmq.hpp>
MLService::MLService(RingBuffer<Tick> &ml_buffer)
    : ml_buffer(ml_buffer)
{
}

void MLService::start(){
    running = true;
    worker = std::thread(&MLService::run, this);
}
void MLService::stop(){
    running = false;
    if(worker.joinable())
        worker.join();
}

void MLService::run(){
    Tick t;
    uint64_t counter = 0;

    while(running){
        if(!ml_buffer.pop(t))
            continue;
        
        if(t.symbol_id != 100)
            continue;
        counter++;
        if(counter % 1000 == 0){
            std::cout
                << "ML PROCESS | SYMBOL=" << t.symbol_id
                << " PRICE=" << t.last_price
                << " TIMESTAMP=" << t.timestamp_ns
                << "\n";
        }
        
    }
}