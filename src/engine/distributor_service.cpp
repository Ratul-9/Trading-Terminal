#include "engine/distributor_service.hpp"
#include <sstream>

Distributor::Distributor(RingBuffer<Tick>& raw, RingBuffer<Tick>& chart, RingBuffer<Tick>& ml)
    : raw_buffer(raw), chart_buffer(chart), ml_buffer(ml)
{

}

void Distributor::start() {
    running = true;
    worker = std::thread(&Distributor::run, this);
}

void Distributor::stop() {
    running = false;
    if (worker.joinable())
        worker.join();
}

void Distributor::run() {
    Tick t;

    while (running) {
        if (!raw_buffer.pop(t))
            continue;

        chart_buffer.push(t);
        ml_buffer.push(t);
    }
}
