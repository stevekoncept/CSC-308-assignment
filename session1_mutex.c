#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ITERATIONS 100000

long counter = 0;
pthread_mutex_t lock;

// Thread function without mutex protection
void* increment_without_mutex(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        counter++; 
    }
    return NULL;
}

// Thread function with mutex protection
void* increment_with_mutex(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);

    // 1. Run WITHOUT Mutex
    counter = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Expected Counter: %d\n", NUM_THREADS * ITERATIONS);
    printf("Without Mutex Lock Counter: %ld (Race conditions likely occurred!)\n\n", counter);

    // 2. Run WITH Mutex
    counter = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_with_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("With Mutex Lock Counter: %ld (Guaranteed to be exact)\n", counter);

    pthread_mutex_destroy(&lock);
    return 0;
}