/*  
================================================================================================================
Name: 29.c
Author: Suchir Okram
Description: Write a program to get scheduling policy and modify the scheduling policy (SCHED_FIFO,
                SCHED_RR).
Date: 7th Sep, 2025
================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<sched.h>
#include<unistd.h>
void print_policy(int pol) {
    switch (pol) {
        case SCHED_FIFO:
            printf("Current policy: SCHED_FIFO\n");
            break;
        case SCHED_RR:
            printf("Current policy: SCHED_RR\n");
            break;
        case SCHED_OTHER:
            printf("Current policy: SCHED_OTHER\n");
            break;
        default:
            printf("Current policy: Not known\n");
            break;
    }
}

int main() {
    int pol;
    struct sched_param prm;

    pol = sched_getscheduler(getpid());
    print_policy(pol);

    prm.sched_priority = 10; 
    if (sched_setscheduler(getpid(), SCHED_FIFO, &prm) == -1) {
        perror("sched_setscheduler SCHED_FIFO");
        exit(EXIT_FAILURE);
    }

    printf("Changed scheduling policy to SCHED_FIFO\n");

    pol = sched_getscheduler(getpid());
    print_policy(pol);

    prm.sched_priority = 10; 
    if (sched_setscheduler(getpid(), SCHED_RR, &prm) == -1) {
        perror("sched_setscheduler SCHED_RR");
        exit(EXIT_FAILURE);
    }
    printf("Changed scheduling policy to SCHED_RR\n");
    pol = sched_getscheduler(getpid());
    print_policy(pol);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q29$ gcc 29.c -o 29
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q29$ ./29
    Current policy: SCHED_OTHER
    sched_setscheduler SCHED_FIFO: Operation not permitted
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q29$ sudo ./29
    [sudo] password for suchir-okram: 
    Current policy: SCHED_OTHER
    Changed scheduling policy to SCHED_FIFO
    Current policy: SCHED_FIFO
    Changed scheduling policy to SCHED_RR
    Current policy: SCHED_RR
================================================================================================================
*/