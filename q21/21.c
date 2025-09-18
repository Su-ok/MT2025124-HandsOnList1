/*  
================================================================================================================
Name: 21.c
Author: Suchir Okram
Description: Write a program, call fork and print the parent and child process id.
Date: 6th Sep, 2025
================================================================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
int main() {
    pid_t pid;
    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    else if (pid == 0) {
        printf("Child process ID: %d, Parent process ID: %d\n", getpid(), getppid());
    }
    else {
        printf("Parent process ID: %d, Child process ID: %d\n", getpid(), pid);
    }

    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q21$ gcc 21.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q21$ ls
    21.c  a.out
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q21$ ./a.out
    Parent process ID: 13270, Child process ID: 13271
    Child process ID: 13271, Parent process ID: 13270
================================================================================================================
*/