#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ITERATIONS 100000

long counter = 0;
pthread_mutex_t lock;

void* increment_without_mutex(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        counter++; 
    }
    return NULL;
}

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

    counter = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Expected Counter: %d\n", NUM_THREADS * ITERATIONS);
    printf("Without Mutex Lock Counter: %ld (Race conditions likely occurred!)\n\n", counter);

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