#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SH_SIZE 1000

int main(int argc, char *argv[]) {
    key_t key1 = atoi(argv[1]);
    key_t key2 = atoi(argv[2]);
    int i;

    int shm1 = shmget(key1, SH_SIZE, 0666);
    int shm2 = shmget(key2, SH_SIZE, 0666);

    int *ptr1 = shmat(shm1, NULL, 0);
    int *ptr2 = shmat(shm2, NULL, 0);

    key_t key_res = ftok("solution.c", 1);
    int shm3 = shmget(key_res, SH_SIZE, 0666 | IPC_CREAT);
    int *ptr3 = shmat(shm3, NULL, 0);

    for (i = 0; i < 100; i++) {
        ptr3[i] = ptr1[i] + ptr2[i];
    }

    shmdt(ptr1);
    shmdt(ptr2);
    shmdt(ptr3);

    printf("%d\n", key_res);

    return 0;
}
