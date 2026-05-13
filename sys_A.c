```c id="p8m2x5"
/*
Q3 System Calls

Write a C program to copy contents of source.txt
to dest.txt using only system calls.

Use:
open()
read()
write()
close()

Verify successful copy using stat().
*/

#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/stat.h>

int main()
{
    int sfd, dfd, n;

    char buf[100];

    struct stat s1, s2;

    // Open source file in read mode
    sfd = open("source.txt", O_RDONLY);

    if(sfd < 0)
    {
        printf("Error opening source file\n");

        exit(1);
    }

    // Open destination file
    dfd = open("dest.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if(dfd < 0)
    {
        printf("Error opening destination file\n");

        close(sfd);

        exit(1);
    }

    // Read from source and write into destination
    while((n = read(sfd, buf, sizeof(buf))) > 0)
    {
        if(write(dfd, buf, n) != n)
        {
            printf("Write error\n");

            close(sfd);
            close(dfd);

            exit(1);
        }
    }

    // Read error check
    if(n < 0)
    {
        printf("Read error\n");
    }

    // Close files
    close(sfd);
    close(dfd);

    // Get file information
    stat("source.txt", &s1);
    stat("dest.txt", &s2);

    // Compare file sizes
    if(s1.st_size == s2.st_size)
        printf("File copied successfully\n");
    else
        printf("File copy failed\n");

    return 0;
}


# Create source file

nano source.txt


# Type some text and save using:
# CTRL + O
# ENTER
# CTRL + X


# Create C file

nano filecopy.c


# Compile program

gcc filecopy.c -o filecopy


# Run program

./filecopy


# Check copied contents

cat dest.txt
