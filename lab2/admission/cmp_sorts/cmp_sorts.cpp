//g++ cmp_sorts.cpp -ltbb

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <execution>

std::vector<int> gen_randv(int size) {
    std::vector<int> v(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, size);

    for (int i = 0; i < size; ++i) {
        v[i] = dis(gen);
    }

    return v;
}

int main() {
    int size = 500000;
    std::cout << "Array size: " << size << " int" << std::endl;

    auto data = gen_randv(size);

    std::vector<int> data_qsort = data;
    std::vector<int> data_par_sort = data;

    auto start = std::chrono::high_resolution_clock::now();
    std::sort(data_qsort.begin(), data_qsort.end());
    auto end = std::chrono::high_resolution_clock::now();
    auto el_time = end - start;
    std::cout << "Quick sort time: " << el_time.count() / 1e+9 << " seconds" << std::endl;

    start = std::chrono::high_resolution_clock::now();
    std::sort(std::execution::par, data_par_sort.begin(), data_par_sort.end());
    end = std::chrono::high_resolution_clock::now();
    el_time = end - start;
    std::cout << "Parallel sort time: " << el_time.count() / 1e+9 << " seconds" << std::endl;

    return 0;
}
