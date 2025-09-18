/*  
================================================================================================================
Name: 22.c
Author: Suchir Okram
Description: Write a program, open a file, call fork, and then write to the file by both the child as well as the
                parent processes. Check output of the file.
Date: 6th Sep, 2025
================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
int main() {
    int fd;
    pid_t pid;
    fd = open("output.txt", O_CREAT|O_WRONLY|O_TRUNC, 0644);
    if (fd<0) {
        perror("open");
        exit(1);
    }

    pid = fork();
    if(pid<0) {
        perror("fork");
        close(fd);
        exit(1);
    }
    else if(pid==0) {
        dprintf(fd, "Child process ID=%d\n", getpid());
        close(fd);
        exit(0);
    }
    else {
        dprintf(fd, "Parent process ID=%d\n", getpid());
        wait(NULL);
        close(fd);
    }
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q22$ ./a.out
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q22$ ls
    22.c  a.out  output.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q22$ cat output.txt
    Parent process ID=13693
    Child process ID=13694 
================================================================================================================
*/