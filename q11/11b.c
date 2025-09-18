/*  
================================================================================================================
Name: 11b.c
Author: Suchir Okram
Description: Write a program to open a file, duplicate the file descriptor and append the file with both the
                descriptors and check whether the file is updated properly or not.
                b. use dup2
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<stdlib.h>
int main() {
    int fd, fd_dup;
    fd=open("test_dup2.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);
    if(fd<0) {
        perror("open");
        exit(1);
    }

    fd_dup=dup2(fd,100);
    if(fd_dup<0) {
        perror("dup2");
        exit(2);
    }

    write(fd, "Suchir ", 7);
    write(fd_dup, "Okram\n", 6);
    close(fd);
    close(fd_dup);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ gcc 11b.c -o 11b
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ ./11b
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ ls
    11a  11a.c  11b  11b.c  test_dup2.txt  test_dup.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ cat test_dup2.txt
    Suchir Okram
================================================================================================================
*/