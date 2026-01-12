#include "io/truedata_client.hpp"
#include <chrono>
#include <random>

TrueDataClient::TrueDataClient(RingBuffer<Tick>& rb)
    : ring_buffer(rb) {}

void TrueDataClient::start() {
    running = true;
    io_thread = std::thread(&TrueDataClient::io_loop, this);
}

void TrueDataClient::stop() {
    running = false;
    if (io_thread.joinable())
        io_thread.join();
}

void TrueDataClient::io_loop() {
    // MOCK DATA SOURCE (replaces TrueData WS for now)
    std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<double> price_dist(100.0, 110.0);

    while (running) {
        Tick t;
        t.timestamp_ns =
            std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::high_resolution_clock::now().time_since_epoch()
            ).count();

        t.symbol_id  = 100;  // mocked symbol
        t.last_price = price_dist(rng);
        t.last_qty   = 10;

        t.bid_price  = t.last_price - 0.02;
        t.ask_price  = t.last_price + 0.02;
        t.bid_size   = 100;
        t.ask_size   = 120;

        ring_buffer.push(t);

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
