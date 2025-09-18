/*  
================================================================================================================
Name: 14.c
Author: Suchir Okram
Description: Write a program to find the type of a file.
                a. Input should be taken from command line.
                b. program should be able to identify any type of a file
Date: 6th Sep, 2025
================================================================================================================
*/

#define _XOPEN_SOURCE 700
#include<stdio.h>
#include<stdlib.h>
#include<sys/stat.h>
#include<unistd.h>
int main(int argc, char *argv[]) {
    if(argc!=2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct stat st;
    if(stat(argv[1], &st)==-1) {
        perror("stat");
        exit(EXIT_FAILURE);
    }

    if(S_ISREG(st.st_mode)) printf("Type: Regular file\n");
    else if(S_ISDIR(st.st_mode)) printf("Type: Directory\n");
    else if(S_ISCHR(st.st_mode)) printf("Type: Character device\n");
    else if(S_ISBLK(st.st_mode)) printf("Type: Block device\n");
    else if(S_ISFIFO(st.st_mode)) printf("Type: FIFO/Named pipe\n");
    else if(S_ISLNK(st.st_mode)) printf("Type: Symbolic link\n");
    else if(S_ISSOCK(st.st_mode)) printf("Type: Socket\n");
    else printf("Type: Unknown\n");

    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q14$ gcc 14.c -o 14
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q14$ ./14 ~/Documents/handsOnList1/q14
    Type: Directory
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q14$ ./14 ~/Documents/commontext.txt
    Type: Regular file
================================================================================================================
*/