/*  
================================================================================================================
Name: 24.c
Author: Suchir Okram
Description: Write a program to create an orphan process.
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
int main() {
    pid_t pid = fork();

    if(pid < 0) {
        perror("fork");
        exit(1);
    }
    else if(pid==0) {
        sleep(5);
        printf("Child process ID: %d, my new parent processID: %d\n", getpid(), getppid());
    }
    else {
        printf("Parent process ID: %d exiting...\n", getpid());
        exit(0);
    }
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q24$ gcc 24.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q24$ ./a.out
    Parent process ID: 14588 exiting...
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q24$ Child process ID: 14589, my new parent processID: 2203
================================================================================================================
*/