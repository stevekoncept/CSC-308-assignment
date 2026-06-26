#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

#define SEGMENT_SIZE 1024

int main() {
    // Generate a unique system IPC key
    key_t shm_key = ftok("shm_buffer_file", 75);
    
    // Allocate the shared memory block segment
    int shmid = shmget(shm_key, SEGMENT_SIZE, 0666 | IPC_CREAT);
    if (shmid < 0) {
        perror("Shared memory allocation failure");
        exit(1);
    }

    pid_t process_id = fork();

    if (process_id < 0) {
        perror("Process fork creation failure");
        exit(1);
    } 
    else if (process_id == 0) {
        // --- Child Process Zone ---
        sleep(2); // Await parent population execution
        
        char shared_msg = (char) shmat(shmid, (void*)0, 0);
        printf("\n[Child Context] Read execution message text: \n--> %s\n", shared_msg);
        
        shmdt(shared_msg); // Detach pointer segment
    } 
    else {
        // --- Parent Process Zone ---
        char shared_msg = (char) shmat(shmid, (void*)0, 0);
        
        printf("[Parent Context] populating text to shared memory space...\n");
        strcpy(shared_msg, "System Core Handshake Code Completed Successfully!");
        
        shmdt(shared_msg); // Detach pointer segment
        
        wait(NULL); // Sync child lifespan cleanup
        shmctl(shmid, IPC_RMID, NULL); // Reclaim allocated system segment
    }

    return 0;
}