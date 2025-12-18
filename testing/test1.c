#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 10000   // Matrix size: NxN
#define THREADS 4

int A[N][N], B[N][N], C1[N][N], C2[N][N];

typedef struct {
    int start_row;
    int end_row;
} thread_data;

/* Fill matrices with values */
void fill_matrices() {
    for(int i = 0 ; i < N ; i++){
        for(int j = 0 ; j < N ; j++){
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }
}

/* Single threaded matrix multiplication */
void single_thread_multiply() {
    for(int i = 0 ; i < N ; i++){
        for(int j = 0 ; j < N ; j++){
            C1[i][j] = 0;
            for(int k = 0 ; k < N ; k++){
                C1[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

/* Thread worker */
void* multiply_part(void* arg) {
    thread_data *data = (thread_data*)arg;

    for(int i = data->start_row ; i < data->end_row ; i++){
        for(int j = 0 ; j < N ; j++){
            C2[i][j] = 0;
            for(int k = 0 ; k < N ; k++){
                C2[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

/* Multithreaded multiplication */
void multi_thread_multiply() {
    pthread_t threads[THREADS];
    thread_data data[THREADS];

    int rows_per_thread = N / THREADS;

    for(int i = 0 ; i < THREADS ; i++){
        data[i].start_row = i * rows_per_thread;

        if(i == THREADS - 1)
            data[i].end_row = N;
        else
            data[i].end_row = data[i].start_row + rows_per_thread;

        pthread_create(&threads[i], NULL, multiply_part, &data[i]);
    }

    for(int i = 0 ; i < THREADS ; i++){
        pthread_join(threads[i], NULL);
    }
}

/* Time calculation */
double time_diff(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + 
          (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main() {
    struct timespec start, end;
    double single_time, multi_time;

    fill_matrices();

    // Single threaded timing
    
    // Multi threaded timing
    clock_gettime(CLOCK_MONOTONIC, &start);
    multi_thread_multiply();
    clock_gettime(CLOCK_MONOTONIC, &end);

    multi_time = time_diff(start, end);
    printf("\nMulti-thread time    : %f seconds", multi_time);
    clock_gettime(CLOCK_MONOTONIC, &start);
    single_thread_multiply();
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    single_time = time_diff(start, end);
    
    printf("\nSingle-thread time   : %f seconds", single_time);
    printf("\nMulti-thread time    : %f seconds", multi_time);

    if(multi_time < single_time)
        printf("\nSpeedup achieved ✅\n");
    else
        printf("\nNo speedup (maybe single core?) ❌\n");

    return 0;
}
