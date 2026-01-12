#pragma once
#include <cstdint>

struct Tick {
    uint64_t timestamp_ns;
    int symbol_id;

    double last_price;
    int last_qty;

    double bid_price;
    double ask_price;

    int bid_size;
    int ask_size;
};
