/*  
================================================================================================================
Name: 20.c
Author: Suchir Okram
Description: Find out the priority of your running program. Modify the priority with nice command.
Date: 6th Sep, 2025
================================================================================================================
*/
#include <stdio.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
int main() {
    int prioty;
    prioty = getpriority(PRIO_PROCESS, 0);
    if (prioty == -1) {
        perror("getpriority");
        return 1;
    }
    printf("Current process PID: %d\n", getpid());
    printf("Current priority (nice value): %d\n", prioty);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q20$ gcc 20.c
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q20$ ls
        20.c  a.out
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q20$ ./a.out
        Current process PID: 12921
        Current priority (nice value): 0
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q20$ nice -n 10 ./a.out
        Current process PID: 12924
        Current priority (nice value): 10
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q20$ sudo nice -n -5 ./a.out
        [sudo] password for suchir-okram: 
        Current process PID: 12928
        Current priority (nice value): -5
================================================================================================================
*/