#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

const int THREADS = 5;
const int ARR_SIZE = 100000;

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

typedef struct {
    int *arr;
    unsigned left_i;
    unsigned right_i;
} Data;

void* merge_sort(void* arg) {
    Data* data = (Data*)arg;
    int *arr = data->arr;
    unsigned left_i = data->left_i;
    unsigned right_i = data->right_i;

    if (left_i < right_i) {
        unsigned mid_i = (left_i + right_i) / 2;

        Data left_data = {arr, left_i, mid_i};
        Data right_data = {arr, mid_i + 1, right_i};

        pthread_t left_thread, right_thread;
        pthread_create(&left_thread, NULL, merge_sort, &left_data);
        pthread_create(&right_thread, NULL, merge_sort, &right_data);

        pthread_join(left_thread, NULL);
        pthread_join(right_thread, NULL);

        int *temp = (int *)calloc(right_i - left_i + 1, sizeof(int));
        int i = left_i; 
        int j = mid_i + 1;
        int k = 0;

        
        while (i <= mid_i && j <= right_i) {
            if (arr[i] <= arr[j]) 
                temp[k++] = arr[i++];
            else
                temp[k++] = arr[j++];
        }

        while (i <= mid_i)
            temp[k++] = arr[i++];

        while (j <= right_i)
            temp[k++] = arr[j++];

        for (i = left_i; i <= right_i; i++)
            arr[i] = temp[i - left_i];

        free(temp);
    }
    return NULL;
}

void parallel_sort(int* arr, int n) {
    pthread_t threads[THREADS];
    int part_size = n / THREADS;

    for (int i = 0; i < THREADS; i++) {
        int left_i = i * part_size;
        int right_i = (i == THREADS - 1) ? (n - 1) : ((i + 1) * part_size - 1);
        Data *data = (Data *)calloc(1, sizeof(Data));
        data->arr = arr;
        data->left_i = left_i;
        data->right_i = right_i;

        //printf("part %d: left=%d, right=%d\n", i, left_i, right_i);
        pthread_create(&threads[i], NULL, merge_sort, data);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

void par_qsort(int* arr, int n) {
    pthread_t threads[THREADS];
    int part_size = n / THREADS;

    for (int i = 0; i < THREADS; i++) {
        int left_i = i * part_size;
        int right_i = (i == THREADS - 1) ? (n - 1) : ((i + 1) * part_size - 1);
        Data *data = (Data *)calloc(1, sizeof(Data));
        data->arr = arr;
        data->left_i = left_i;
        data->right_i = right_i;

        //printf("part %d: left=%d, right=%d\n", i, left_i, right_i);
        pthread_create(&threads[i], NULL, merge_sort, data);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

double calc_time(unsigned arr_size) {
    int *arr = (int *)calloc(ARR_SIZE, sizeof(int));

    srand(time(NULL));
    for (int i = 0; i < ARR_SIZE; i++) {
        arr[i] = rand() % ARR_SIZE;
    }
    // printf("Array: ");
    // for (int i = 0; i < ARR_SIZE; i++) {
    //     printf("%d ", arr[i]);
    // }
    // printf("\n");

    clock_t start_time = clock();
    parallel_sort(arr, ARR_SIZE);
    clock_t end_time = clock();
    double par_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Parallel sort time: %.3f sec\n", par_time);
    // printf("Array: ");
    // for (int i = 0; i < ARR_SIZE; i++) {
    //     printf("%d ", arr[i]);
    // }
    // printf("\n");

    for (int i = 0; i < ARR_SIZE; i++) {
        arr[i] = rand() % 1000000;
    }

    start_time = clock();
    qsort(arr, ARR_SIZE, sizeof(int), compare);
    end_time = clock();
    double qsort_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("qsort time: %.5f seconds\n", qsort_time);

    free(arr);
    return 0;
}

int main() {
    calc_time(ARR_SIZE);
}