/*  
================================================================================================================
Name: 27b.c
Author: Suchir Okram
Description: Write a program to execute ls -Rl by the following system calls
                b. execlp
Date: 7th Sep, 2025
================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main() {
    execlp("ls", "ls", "-Rl", (char *)NULL);
    printf("\n");
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ ls
    27  27a.c  27b.c  27c.c  27d.c  27e.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ gcc 27b.c -o 27b
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ ./27b
    .:
    total 40
    -rwxrwxr-x 1 suchir-okram suchir-okram 16000 Sep  7 19:31 27
    -rw-rw-r-- 1 suchir-okram suchir-okram   643 Sep  7 19:32 27a.c
    -rwxrwxr-x 1 suchir-okram suchir-okram 16008 Sep  7 19:35 27b
    -rw-rw-r-- 1 suchir-okram suchir-okram   350 Sep  7 19:35 27b.c
    -rw-rw-r-- 1 suchir-okram suchir-okram     0 Sep  7 19:33 27c.c
    -rw-rw-r-- 1 suchir-okram suchir-okram     0 Sep  7 19:33 27d.c
    -rw-rw-r-- 1 suchir-okram suchir-okram     0 Sep  7 19:33 27e.c
================================================================================================================
*/
