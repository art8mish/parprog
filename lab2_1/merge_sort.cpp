//g++ -std=c++17 -O2 -Wall -fopenmp merge_sort.cpp -o msort

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <omp.h>

void merge(std::vector<int>& arr, int l, int mid, int r) {
    std::vector<int> tmp(r - l + 1);
    int i = l; 
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= r) {
        if (arr[i] <= arr[j])
            tmp[k++] = arr[i++];
        else
            tmp[k++] = arr[j++];
    }

    while (i <= mid) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];

    for (int idx = 0; idx < k; ++idx) {
        arr[l + idx] = tmp[idx];
    }
}

void merge_sort(std::vector<int>& arr, int l, int r) {
    if (l < r) {
        int mid = l + (r - l) / 2;
        merge_sort(arr, l, mid);
        merge_sort(arr, mid + 1, r);
        merge(arr, l, mid, r);
    }
}

void merge_sort_par(std::vector<int>& arr, int l, int r, int threshold=1000) {
    if (l < r) {
        int len = r - l;
        int mid = l + len / 2;

        #pragma omp task shared(arr) if(len > threshold)
        merge_sort_par(arr, l, mid, threshold);

        #pragma omp task shared(arr) if(len > threshold)
        merge_sort_par(arr, mid + 1, r, threshold);

        #pragma omp taskwait
        merge(arr, l, mid, r);
    }
}

int benchmark_basic(std::vector<int>& arr, const int& size) {
    auto start = std::chrono::steady_clock::now();
    merge_sort(arr, 0, size - 1);
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    return dur.count();
}


int benchmark_par(std::vector<int>& arr, const int& size) {
    auto start = std::chrono::steady_clock::now();
    #pragma omp parallel
    {
        #pragma omp single
        merge_sort_par(arr, 0, size - 1, 100);
    }
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    return dur.count();
}

int find_best_threshold(const int& size) {
    std::vector<int> arr(size);
    for (size_t i = 0; i < size; ++i)
        arr[i] = rand() % size;

    std::vector<int> basic_copy = arr;
    auto basic_dur = benchmark_basic(basic_copy, size);

    const size_t thr_size = 200;
    const size_t thr_delta = 1;

    std::vector<size_t> thresholds(thr_size);
    for (size_t i = 0; i < thr_size; ++i)
        thresholds[i] = i * thr_delta;

    size_t best_thr = 0;
    int64_t basic_thr = 0;
    int64_t best_dur = -1;
    for (size_t thr : thresholds) {
        std::vector<int> arr_copy = arr;

        auto start = std::chrono::steady_clock::now();

        #pragma omp parallel
        {
            #pragma omp single
            merge_sort_par(arr_copy, 0, size - 1, thr);
        }

        auto end = std::chrono::steady_clock::now();
        auto dur_ = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        int64_t dur = dur_.count();
        std::cout << thr << ": dur=" << dur << std::endl;
        if (basic_thr == 0 && dur < basic_dur) {
            basic_thr = thr;
            std::cout << "basic beat threshold (" << basic_dur << " ms): " << basic_thr << std::endl;
        }


        if (best_dur == -1 || dur < best_dur) {
            best_dur = dur;
            best_thr = thr;
        }
    }
    return best_thr;
}


int main() {
    const size_t size = 1000000;
    std::vector<int> arr(size);

    for (size_t i = 0; i < size; ++i)
        arr[i] = rand() % size;
    std::vector<int> arr_copy = arr;

    auto dur = benchmark_basic(arr, size);
    std::cout << "basic: " << dur << " ms" << std::endl;

    dur = benchmark_par(arr_copy, size);
    std::cout << "openmp: " << dur << " ms" << std::endl;

    auto best_thr = find_best_threshold(size);
    std::cout << "best threshold: " << best_thr << std::endl;

    return 0;
}