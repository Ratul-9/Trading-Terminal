#pragma once
#include <atomic>
#include <vector>

template<typename T>
class RingBuffer {
public:
    explicit RingBuffer(size_t size)
        : buffer(size), capacity(size) {}

    bool push(const T& item) {
        size_t next = (write_idx + 1) % capacity;
        if (next == read_idx.load(std::memory_order_acquire)) {
            return false; // buffer full
        }
        buffer[write_idx] = item;
        write_idx = next;
        return true;
    }

    bool pop(T& item) {
        if (read_idx.load(std::memory_order_relaxed) == write_idx) {
            return false; // empty
        }
        item = buffer[read_idx];
        read_idx = (read_idx + 1) % capacity;
        return true;
    }

private:
    std::vector<T> buffer;
    const size_t capacity;

    size_t write_idx{0};
    std::atomic<size_t> read_idx{0};
};
