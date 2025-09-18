/*  
================================================================================================================
Name: 19.c
Author: Suchir Okram
Description: Write a program to find out time taken to execute getpid system call. 
                Use time stamp counter.
Date: 6th Sep, 2025'
================================================================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include<sys/types.h>
#include <x86intrin.h>
int main() {
    unsigned long long start, end;
    pid_t pid;
    start = __rdtsc();
    pid = getpid();
    end = __rdtsc();
    printf("PID: %d\n", pid);
    printf("Time taken for getpid() in CPU cycles: %llu\n", end - start);

    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q19$ gcc 19.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q19$ ls
    19.c  a.out
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q19$ ./a.out
    PID: 13423
    Time taken for getpid() in CPU cycles: 22300
================================================================================================================
*/