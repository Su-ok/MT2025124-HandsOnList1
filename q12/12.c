/*  
================================================================================================================
Name: 12.c
Author: Suchir Okram
Description: Write a program to find out the opening mode of a file. Use fcntl.
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<stdlib.h>
void chk_mod(int fd) {
    int flg=fcntl(fd, F_GETFL);
    if(flg<0) {
        perror("fcntl");
        exit(2);
    }
    int accmode=flg & O_ACCMODE;

    if(accmode==O_RDONLY)   
        printf("File opened in READ ONLY mode\n");
    else if(accmode==O_WRONLY) 
        printf("File opened in WRITE ONLY mode\n");
    else if(accmode==O_RDWR)
        printf("File opened in RD/WR mode\n");

    if(flg & O_APPEND)
        printf("O_APPEND flag is set\n");
    if(flg & O_NONBLOCK)
        printf("O_NONBLOCK flag is set\n");
    if(flg & O_SYNC)
        printf("O_SYNC flag is set\n");
}

int main(int argc, char *argv[]) {
    if(argc!=2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    int fd=open(argv[1], O_RDWR | O_APPEND);
    if(fd<0) {
        perror("open");
        exit(1);
    }
    chk_mod(fd);
    close(fd);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q12$ gcc 12.c -o 12
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q12$ ./12 ~/Documents/commontext.txt
    File opened in RD/WR mode
    O_APPEND flag is set
================================================================================================================
*/