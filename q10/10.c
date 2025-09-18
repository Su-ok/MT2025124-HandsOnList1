/*  
================================================================================================================
Name: 10.c
Author: Suchir Okram
Description: Write a program to open a file with read write mode, write 10 bytes, move the file pointer by 10
                bytes (use lseek) and write again 10 bytes.
                a. check the return value of lseek
                b. open the file with od and check the empty spaces in between the data.
Date: 6th Sep, 2025
================================================================================================================
*/

#include<unistd.h>
#include<fcntl.h>
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char *argv[]) {
    if(argc!=2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int fd=open(argv[1], O_RDWR| O_CREAT| O_TRUNC, 0644);
    if(fd<0) {
        perror("open");
        exit(2);
    }

    const char data1[]="ZZZZZZZZZZ";
    if(write(fd, data1, 10)!=10) {
        perror("write first");
        close(fd);
        exit(3);
    }

    off_t pos=lseek(fd, 10, SEEK_CUR);
    if(pos==(off_t)-1) {
        perror("lseek");
        close(fd);
        exit(4);
    }
    printf("After lseek, file pointer is at: %lld\n", (long long)pos);

    const char data2[]="YYYYYYYYZX";
    if(write(fd, data2, 10)!=10) {
        perror("write second");
        close(fd);
        exit(5);
    }
    close(fd);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q10$ gcc 10.c -o 10
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q10$ ./10 file10.txt
    After lseek, file pointer is at: 20
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q10$ ls -l file10.txt
    -rw-r--r-- 1 suchir-okram suchir-okram 30 Sep  6 19:56 file10.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q10$ od -c file10.txt
    0000000   Z   Z   Z   Z   Z   Z   Z   Z   Z   Z  \0  \0  \0  \0  \0  \0
    0000020  \0  \0  \0  \0   Y   Y   Y   Y   Y   Y   Y   Y   Z   X
    0000036
================================================================================================================
*/