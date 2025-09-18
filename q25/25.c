/*  
================================================================================================================
Name: 25.c
    Author: Suchir Okram
    Description: Write a program to create three child processes. The parent should wait for a particular child (use
                    waitpid system call).
    Date: 6th Sep, 2025
================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
int main() {
    pid_t pid1, pid2, pid3;
    int status;

    pid1 = fork();
    if (pid1 == 0) {
        printf("Child 1: PID: %d, PPID: %d\n", getpid(), getppid());
        sleep(2);
        exit(1);
    }
    pid2 = fork();
    if (pid2 == 0) {
        printf("Child 2: PID: %d, PPID: %d\n", getpid(), getppid());
        sleep(4);
        exit(2);
    }

    pid3 = fork();
    if (pid3 == 0) {
        printf("Child 3: PID: %d, PPID: %d\n", getpid(), getppid());
        sleep(6);
        exit(3);
    }

    printf("Parent: PID: %d created children %d, %d, %d\n", getpid(), pid1, pid2, pid3);
    pid_t w = waitpid(pid2, &status, 0);
    if (w == -1) {
        perror("waitpid");
    } else {
        printf("Parent: waited for child with PID: %d\n", w);
        if (WIFEXITED(status)) {
            printf("Child %d exited with status %d\n", w, WEXITSTATUS(status));
        }
    }

    while (wait(NULL) > 0);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q25$ gcc 25.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q25$ ./a.out
    Child 1: PID: 14769, PPID: 14768
    Parent: PID: 14768 created children 14769, 14770, 14771
    Child 2: PID: 14770, PPID: 14768
    Child 3: PID: 14771, PPID: 14768
    Parent: waited for child with PID: 14770
    Child 14770 exited with status 2
================================================================================================================
*/