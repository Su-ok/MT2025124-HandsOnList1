/*  
================================================================================================================
Name: 23.c
Author: Suchir Okram
Description: Write a program to create a Zombie state of the running program.
Date: 6th Sep, 2025
================================================================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include<sys/types.h>
int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    else if (pid == 0) {
        printf("Child process ID: %d exiting..\n", getpid());
        exit(0);
    }
    else {
        printf("Parent process ID: %d, child PID: %d\n", getpid(), pid);
        printf("Sleeping... check 'ps aux | grep %d' in another terminal.\n", pid);
        sleep(30);
    }
    return 0;
}
/* 
================================================================================================================
SAMPLE OUTPUT:
    Terminal 1: 
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q23$ gcc 23.c
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q23$ ./a.out
        Parent process ID: 14323, child PID: 14324
        Sleeping... check 'ps aux | grep 14324' in another terminal.
        Child process ID: 14324 exiting..

    Terminal 2:
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q23$ ps aux | grep 14324
        suchir-+   14324  0.0  0.0      0     0 pts/1    Z+   18:38   0:00 [a.out] <defunct>
        suchir-+   14327  0.0  0.0  17812  2288 pts/0    S+   18:38   0:00 grep --color=auto 14324
================================================================================================================
*/
