/*
Q3 System Calls

Write a C program for a student attendance app.

Create child process using fork().

Parent writes:
"Parent attended"

Child writes:
"Child attended"

Both processes write into same file using
open() and write() system calls.

Parent waits for child using wait().
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/wait.h>

int main()
{
    pid_t pid;

    int fd;

    // Create child process
    pid = fork();

    // Fork failure
    if(pid < 0)
    {
        perror("Fork failed");

        exit(1);
    }

    // Child process
    if(pid == 0)
    {
        printf("Child PID: %d\n", getpid());

        printf("Parent PID: %d\n", getppid());

        // Open attendance file
        fd = open("attendance.txt",
                  O_WRONLY | O_CREAT | O_APPEND,
                  0644);

        // File open error
        if(fd < 0)
        {
            perror("File open failed");

            exit(1);
        }

        char msg[] = "Child attended\n";

        // Write child entry
        write(fd, msg, sizeof(msg)-1);

        // Close file
        close(fd);

        exit(0);
    }

    // Parent process
    else
    {
        // Wait for child completion
        wait(NULL);

        printf("Parent PID: %d\n", getpid());

        // Open attendance file
        fd = open("attendance.txt",
                  O_WRONLY | O_CREAT | O_APPEND,
                  0644);

        // File open error
        if(fd < 0)
        {
            perror("File open failed");

            exit(1);
        }

        char msg[] = "Parent attended\n";

        // Write parent entry
        write(fd, msg, sizeof(msg)-1);

        // Close file
        close(fd);
    }

    return 0;
}


# Create file

gedit attendance.c


# Compile

gcc attendance.c -o attendance


# Run

./attendance


# Check attendance file

cat attendance.txt