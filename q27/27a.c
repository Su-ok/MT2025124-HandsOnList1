/*  
================================================================================================================
Name: 27a.c
Author: Suchir Okram
Description: Write a program to execute ls -Rl by the following system calls
                a. execl
Date: 7th Sep, 2025
================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main() {
    execl("/bin/ls", "ls", "-Rl", (char *)NULL);
    printf("\n");
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ gcc 27a.c -o 27
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ ./27
    .:
    total 20
    -rwxrwxr-x 1 suchir-okram suchir-okram 16000 Sep  7 19:31 27
    -rw-rw-r-- 1 suchir-okram suchir-okram   352 Sep  7 19:30 27a.c
================================================================================================================
*/