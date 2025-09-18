/*  
================================================================================================================
Name: 27d.c
Author: Suchir Okram
Description: Write a program to execute ls -Rl by the following system calls
                d. execv
Date: 7th Sep, 2025
================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main() {
    char *argv[] = {"ls", "-Rl", NULL};
    execv("/bin/ls", argv);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ gcc 27d.c -o 27d
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ ./27d
    .:
    total 80
    -rwxrwxr-x 1 suchir-okram suchir-okram 16000 Sep  7 19:31 27
    -rw-rw-r-- 1 suchir-okram suchir-okram   643 Sep  7 19:32 27a.c
    -rwxrwxr-x 1 suchir-okram suchir-okram 16008 Sep  7 19:35 27b
    -rw-rw-r-- 1 suchir-okram suchir-okram  1085 Sep  7 19:39 27b.c
    -rwxrwxr-x 1 suchir-okram suchir-okram 16008 Sep  7 19:38 27c
    -rw-rw-r-- 1 suchir-okram suchir-okram  1058 Sep  7 19:39 27c.c
    -rwxrwxr-x 1 suchir-okram suchir-okram 16008 Sep  7 19:41 27d
    -rw-rw-r-- 1 suchir-okram suchir-okram   354 Sep  7 19:40 27d.c
    -rw-rw-r-- 1 suchir-okram suchir-okram     0 Sep  7 19:33 27e.c
================================================================================================================
*/