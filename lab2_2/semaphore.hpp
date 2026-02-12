#pragma once

#include <atomic>
#include <cstdint>
#include <cerrno>
#include <unistd.h>
#include <linux/futex.h>
#include <sys/syscall.h>

class Semaphore {
    std::atomic<int> count_;

    static long futex(void* addr, int op, int val) {
        return syscall(SYS_futex, addr, op, val, nullptr, nullptr, 0);
    }

public:
    explicit Semaphore(int count = 0) : count_(count) {}

    void post() noexcept {
        int old = count_.fetch_add(1, std::memory_order_acq_rel);
        if (old < 0)
            futex(&count_, FUTEX_WAKE, 1);
            //                         ^ - thread amount
    }

    void wait() noexcept {
        int old = count_.fetch_sub(1, std::memory_order_acq_rel);
        if (old <= 0)
            while (futex(&count_, FUTEX_WAIT, old - 1) != 0 && errno != EAGAIN);
    }
};