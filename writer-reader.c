//writer.c

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

struct student
{
    char name[50];
    int m1, m2, m3;
};

int main()
{
    // generate unique key
    key_t key = ftok("file", 65);

    // create shared memory
    int shmid = shmget(key, sizeof(struct student), 0666 | IPC_CREAT);

    // pointer for shared memory
    struct student *s;

    // attach shared memory
    s = (struct student *)shmat(shmid, NULL, 0);

    // take input
    printf("Enter student name: ");
    scanf("%s", s->name);

    printf("Enter 3 subject marks: ");
    scanf("%d%d%d", &s->m1, &s->m2, &s->m3);

    printf("\nData stored in shared memory\n");

    // detach shared memory
    shmdt(s);

    return 0;
}

//reader.c
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

struct student
{
    char name[50];
    int m1, m2, m3;
};

int main()
{
    // generate same key
    key_t key = ftok("file", 65);

    // access shared memory
    int shmid = shmget(key, sizeof(struct student), 0666);

    // pointer for shared memory
    struct student *s;

    // attach shared memory
    s = (struct student *)shmat(shmid, NULL, 0);

    // calculate total
    int total = s->m1 + s->m2 + s->m3;

    // calculate percentage
    float per = total / 3.0;

    char grade;

    // find grade
    if(per >= 75)
        grade = 'A';
    else if(per >= 60)
        grade = 'B';
    else if(per >= 40)
        grade = 'C';
    else
        grade = 'F';

    // display result
    printf("\nStudent Name : %s\n", s->name);
    printf("Total Marks  : %d\n", total);
    printf("Percentage   : %.2f\n", per);
    printf("Grade        : %c\n", grade);

    // detach shared memory
    shmdt(s);

    // delete shared memory
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}
