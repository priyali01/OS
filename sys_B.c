/*
Q3 System Calls

Write a C program for interprocess communication
using pipe().

Parent sends message:
"Hello from parent"

Child reads message and converts it into uppercase
using toupper().
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<ctype.h>
#include<string.h>
#include<sys/wait.h>

int main()
{
    int fd[2];

    pid_t pid;

    char msg[] = "Hello from parent";

    char buf[100];

    int i;

    // Create pipe
    if(pipe(fd) < 0)
    {
        perror("Pipe failed");

        exit(1);
    }

    // Create child process
    pid = fork();

    // Fork failure
    if(pid < 0)
    {
        perror("Fork failed");

        exit(1);
    }

    // Parent process
    if(pid > 0)
    {
        // Close read end
        close(fd[0]);

        // Write message into pipe
        write(fd[1], msg, strlen(msg) + 1);

        // Close write end
        close(fd[1]);

        // Wait for child
        wait(NULL);
    }

    // Child process
    else
    {
        // Close write end
        close(fd[1]);

        // Read from pipe
        read(fd[0], buf, sizeof(buf));

        // Convert into uppercase
        for(i = 0; buf[i] != '\0'; i++)
        {
            buf[i] = toupper(buf[i]);
        }

        printf("Message from parent in uppercase:\n");

        printf("%s\n", buf);

        // Close read end
        close(fd[0]);
    }

    return 0;
}


# Create file

gedit pipe_comm.c


# Compile

gcc pipe_comm.c -o pipe_comm


# Run

./pipe_comm