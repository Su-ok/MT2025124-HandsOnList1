/*  
================================================================================================================
Name: 27c.c
Author: Suchir Okram
Description: Write a program to execute ls -Rl by the following system calls
                c. execle
Date: 7th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main() {
    execle("/bin/ls", "ls", "-Rl", (char *)NULL, NULL);
    printf("\n");
    return 0;
}
/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ gcc 27c.c -o 27c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q27$ ./27c
    .:
    total 60
    -rwxrwxr-x 1 suchir-okram suchir-okram 16000 Sep  7 19:31 27
    -rw-rw-r-- 1 suchir-okram suchir-okram   643 Sep  7 19:32 27a.c
    -rwxrwxr-x 1 suchir-okram suchir-okram 16008 Sep  7 19:35 27b
    -rw-rw-r-- 1 suchir-okram suchir-okram  1085 Sep  7 19:36 27b.c
    -rwxrwxr-x 1 suchir-okram suchir-okram 16008 Sep  7 19:38 27c
    -rw-rw-r-- 1 suchir-okram suchir-okram   361 Sep  7 19:38 27c.c
    -rw-rw-r-- 1 suchir-okram suchir-okram     0 Sep  7 19:33 27d.c
    -rw-rw-r-- 1 suchir-okram suchir-okram     0 Sep  7 19:33 27e.c
================================================================================================================
*/