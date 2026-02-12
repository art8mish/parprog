// g++ -std=c++17 -O2 -Wall -pthread -I. main.cpp -o semtest

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

#include "semaphore.hpp"

Semaphore sem {0};
std::atomic<unsigned> completed{0};

void worker(int id, int iterations) {
    for (int j = 0; j < iterations; ++j) {
        sem.wait();
        std::cout << "Worker " << id << ": got permit (iter " << j << ")\n";
        completed.fetch_add(1, std::memory_order_relaxed);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    const unsigned num_threads = 5;
    const unsigned iterations = 3;

    std::vector<std::thread> workers;
    for (unsigned i = 0; i < num_threads; ++i)
        workers.emplace_back(worker, i, iterations);

    for (unsigned i = 0; i < num_threads * iterations; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Main: posting permit #" << (i + 1) << "\n";
        sem.post();
    }

    for (auto& t : workers) {
        t.join();
    }
    std::cout << "Done. Total tasks: " << completed.load() << std::endl;
    return 0;
}