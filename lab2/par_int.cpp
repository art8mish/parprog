#include <atomic>
#include <cmath>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>


double f(double x) { return std::sin(1 / x); }

const int GRAD_RATE = 5;
double grad_f(double x) { return - std::cos(1 / x) / (x * x); }

double adapt_step(double x, double step) {
    return step / (1 + GRAD_RATE * std::abs(grad_f(x)));
}

void worker(double a, double b, int n_intervals,
            std::atomic<int> &next_interval, double &result,
            std::mutex &result_mutex, double base_step) {
    double sum = 0;

    while (true) {
        int i = next_interval.fetch_add(1);
        if (i >= n_intervals)
            break;

        double x1 = a + (b - a) * i / n_intervals;
        double x2 = a + (b - a) * (i + 1) / n_intervals;
        double dx = x2 - x1;

        double step = adapt_step(x1, base_step);
        int sub_steps = std::max(1, static_cast<int>(std::ceil(dx / step)));
        double sub_dx = dx / sub_steps;

        for (int j = 0; j < sub_steps; ++j) {
            double sub_x = x1 + j * sub_dx;
            double mid = sub_x + sub_dx / 2;
            sum += f(mid) * sub_dx;
        }
    }

    std::lock_guard<std::mutex> lock(result_mutex);
    result += sum;
}

double parallel_integrate(double a, double b, 
                          int n_threads, int n_intervals) {
    std::atomic<int> next_interval(0);
    std::mutex result_mutex;

    double result = 0;
    double step = (b - a) / n_intervals;

    std::vector<std::thread> threads;
    for (int i = 0; i < n_threads; ++i)
        threads.emplace_back(worker, a, b, n_intervals,
                             std::ref(next_interval), std::ref(result),
                             std::ref(result_mutex), step);

    for (auto &t : threads)
        t.join();

    return result;
}

int main() {
    double a = 1;
    double b = 10;
    int n_threads = 10;
    int n_intervals = 1000000;

    auto start_time = std::chrono::high_resolution_clock::now();
    double result = parallel_integrate(a, b, n_threads, n_intervals);
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time);
    
    std::cout << "Result: " << result << std::endl;
    std::cout << "Integration time (" << n_threads << " threads): " << duration.count()/1000000  << " ms" << std::endl;
    return 0;
}