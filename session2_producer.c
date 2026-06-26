#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

sem_t mutex_sem, empty, full;

void* producer(void* arg) {
    for (int i = 0; i < 10; i++) {
        int item = rand() % 100;

        sem_wait(&empty);
        sem_wait(&mutex_sem);

        buffer[in] = item;
        printf("Producer placed item %d at slot %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex_sem);
        sem_post(&full);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < 10; i++) {
        sem_wait(&full); 
        sem_wait(&mutex_sem);

        int item = buffer[out];
        printf("Consumer consumed item %d from slot %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex_sem);
        sem_post(&empty);
        sleep(2);
    }
    return NULL;
}

int main() {
    pthread_t prod_tid, cons_tid;

    sem_init(&mutex_sem, 0, 1);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    pthread_create(&prod_tid, NULL, producer, NULL);
    pthread_create(&cons_tid, NULL, consumer, NULL);

    pthread_join(prod_tid, NULL);
    pthread_join(cons_tid, NULL);

    sem_destroy(&mutex_sem);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}