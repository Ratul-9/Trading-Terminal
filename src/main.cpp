#include <iostream>
#include <thread>
#include <chrono>
#include <random>

#include "core/tick.hpp"
#include "transport/ring_buffer.hpp"
#include "engine/chart_service.hpp"
void simulator_producer(RingBuffer<Tick>& rb) {
    std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<double> price_move(-0.05, 0.05);
    std::uniform_int_distribution<int> qty_dist(1, 500);
    Tick t;


    double price = 100.0;

    while (true) {
        

        t.timestamp_ns =
            std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::high_resolution_clock::now().time_since_epoch()
            ).count();

        price += price_move(rng);

        t.symbol_id  = 100;
        t.last_price = price;
        t.last_qty   = qty_dist(rng);

        double spread = 0.02;
        t.bid_price  = price - spread;
        t.ask_price  = price + spread;
        t.bid_size   = qty_dist(rng);
        t.ask_size   = qty_dist(rng);

        if (!rb.push(t)) {
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void ringbuffer_consumer(RingBuffer<Tick>& rb) {
    Tick t;
    uint64_t counter = 0;

    while (true) {
        if (rb.pop(t)) {
            counter++;
            
            if(counter % 1000 == 0){
                std::cout
                    << "RB POP | SYMBOL=" << t.symbol_id
                    << " PRICE=" << t.last_price
                    << " BID=" << t.bid_price
                    << " ASK=" << t.ask_price
                    << "\n";
            }
        }
    }
}

int main() {
    RingBuffer<Tick> ring_buffer(4096);

    std::thread producer(simulator_producer, std::ref(ring_buffer));
    ChartService chart_service(ring_buffer);
    chart_service.start();
    //std::thread consumer(ringbuffer_consumer, std::ref(ring_buffer));

    producer.join();
    chart_service.stop();
    //consumer.join();

    return 0;
}
