/*  
================================================================================================================
Name: 4.c
Author: Suchir Okram
Description: Write a program to open an existing file with read write mode. Try O_EXCL flag also.
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>
#include<string.h>

int main() {
    int fd;
    const char* filename="CreateText.txt";

    fd=open(filename, O_RDWR);
    if(fd==-1) {
        perror("Error opening existing file");

    }
    else {
        printf("File opened successfully with FD: %d\n", fd);
        close(fd);
    }

    // Try O_CREAT or O_EXCL
    fd=open(filename, O_CREAT | O_EXCL | O_RDWR, 0644);
    if(fd==-1) {
        printf("Failed to create file with O_EXCL: %s\n", strerror(errno));

    }
    else {
        printf("File created successfully with FD: %d\n", fd);
        close(fd);
    }

    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q4$ gcc 4.c -o 4
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q4$ ./4
    Error opening existing file: No such file or directory
    File created successfully with FD: 3
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q4$ ./4
    File opened successfully with FD: 3
    Failed to create file with O_EXCL: File exists
================================================================================================================
*/