#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_NUM 200000
#define NUM_THREADS 16

// Shared resources
int total_primes = 0;
pthread_mutex_t mutex;

// Structure to pass range data to threads
typedef struct {
    int start;
    int end;
} ThreadData;

// Highly efficient prime checking function
bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    // Check up to the square root of n (using i*i to avoid the math library)
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

// Thread routine
void* count_primes(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int local_count = 0;

    // Process the assigned segment
    for (int i = data->start; i <= data->end; i++) {
        if (is_prime(i)) {
            local_count++;
        }
    }

    // Lock the mutex ONLY once per thread to update the global counter safely
    pthread_mutex_lock(&mutex);
    total_primes += local_count;
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    // Initialize the mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        perror("Mutex initialization failed");
        return 1;
    }

    // Divide the workload equally (200,000 / 16 = 12,500 numbers per thread)
    int segment_size = MAX_NUM / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start = i * segment_size + 1;
        // Ensure the very last thread covers exactly up to MAX_NUM
        thread_data[i].end = (i == NUM_THREADS - 1) ? MAX_NUM : (i + 1) * segment_size;
        
        // Create the thread and pass its specific range
        if (pthread_create(&threads[i], NULL, count_primes, (void*)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all 16 threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up the mutex
    pthread_mutex_destroy(&mutex);

    // Print the exact expected output
    printf("The synchronized total number of prime numbers between 1 and %d is %d\n", MAX_NUM, total_primes);

    return 0;
}
