#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t total_allowed;

void* worker_thread(void* arg) {
    long id = (long)arg;
    
    printf("Thread %ld is requesting access...\n", id);
    sem_wait(&total_allowed);
    
    printf("Thread %ld successfully entered the execution zone.\n", id);
    sleep(2); // Simulate active execution context
    
    printf("Thread %ld is exiting and freeing resource.\n", id);
    sem_post(&total_allowed);
    
    return NULL;
}

int main() {
    pthread_t threads[4];
    
    // Initialize semaphore allowing up to 2 threads inside simultaneously
    sem_init(&total_allowed, 0, 2); 

    for (long i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, worker_thread, (void*)i);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&total_allowed);
    return 0;
}