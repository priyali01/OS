//producer-consumer.c

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

struct data
{
    int num;
    int sq;
};

int main()
{
    // generate key
    key_t key = ftok("file", 65);

    // create shared memory
    int shmid = shmget(key, sizeof(struct data), 0666 | IPC_CREAT);

    // shared memory pointer
    struct data *d;

    // attach shared memory
    d = (struct data *)shmat(shmid, NULL, 0);

    // produce number
    printf("Enter number: ");
    scanf("%d", &d->num);

    printf("Parent produces number = %d\n", d->num);

    // wait for consumer
    sleep(10);

    // read result
    printf("Parent reads result = %d\n", d->sq);

    // detach shared memory
    shmdt(d);

    // delete shared memory
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}


#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

struct data
{
    int num;
    int sq;
};

int main()
{
    // generate key
    key_t key = ftok("file", 65);

    // access shared memory
    int shmid = shmget(key, sizeof(struct data), 0666);

    // shared memory pointer
    struct data *d;

    // attach shared memory
    d = (struct data *)shmat(shmid, NULL, 0);

    // read number
    printf("Child reads number = %d\n", d->num);

    // compute square
    d->sq = d->num * d->num;

    printf("Child computes square = %d\n", d->sq);

    // detach shared memory
    shmdt(d);

    return 0;
}
