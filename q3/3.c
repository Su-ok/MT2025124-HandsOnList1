/*  
================================================================================================================
Name: 3.c
Author: Suchir Okram
Description: Write a program to create a file and print the 
            file descriptor value. Use creat ( ) system call.
Date: 6th Sep, 2025 
================================================================================================================    
*/
#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>

int main() {
    int fd;

    fd=creat("CreateTExt.txt", 0644);
    if(fd==-1) {
        perror("creat");
        return 1;
    }

    printf("File created successfully with file descriptor: %d\n", fd);

    close(fd);

    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q3$ gcc 3.c -o createProcess
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q3$ ls
    3.c  createProcess
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q3$ ./createProcess
    File created successfully with file descriptor: 3
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q3$ ls
    3.c  createProcess  CreateTExt.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q3$ ls -l CreateTExt.txt
    -rw-r--r-- 1 suchir-okram suchir-okram 0 Sep  6 10:39 CreateTExt.txt
================================================================================================================
*/