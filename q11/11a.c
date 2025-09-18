/*  
================================================================================================================
Name: 11a.c
Author: Suchir Okram
Description: Write a program to open a file, duplicate the file descriptor and append the file with both the
                descriptors and check whether the file is updated properly or not.
                a. use dup
Date: 6th Sep, 2025
================================================================================================================    
*/

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

int main() {
    int fd, fd_dup;

    fd = open("test_dup.txt", O_WRONLY| O_CREAT| O_TRUNC, 0644);
    if (fd<0) {
        perror("open");
        exit(1);
    }

    fd_dup = dup(fd);
    if (fd_dup < 0) {
        perror("dup");
        exit(2);
    }

    if (write(fd, "Hello ", 6)!=6) {
        perror("write fd");
    }

    if (write(fd_dup, "World\n", 6) != 6) {
        perror("write fd_dup");
    }

    close(fd);
    close(fd_dup);
    return 0;
}
/*  
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ gcc 11a.c -o 11a
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ ./11a
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ ls
    11a  11a.c  test_dup.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ cat test_dup.txt
    Hello World
================================================================================================================
*/