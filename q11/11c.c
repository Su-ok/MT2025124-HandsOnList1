/*  
================================================================================================================
Name: 11c.c
Author: Suchir Okram
Description: Write a program to open a file, duplicate the file descriptor and append the file with both the
                descriptors and check whether the file is updated properly or not.
                c. use fcntl
Date: 6th Sep, 2025
================================================================================================================    
*/

#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<stdlib.h>

int main() {
    int fd, fd_dup;
    fd=open("test_fcntl.txt", O_WRONLY| O_CREAT| O_TRUNC, 0644);
    if(fd<0) {
        perror("open");
        exit(1);
    }
    fd_dup=fcntl(fd, F_DUPFD, 0);
    if(fd_dup<0) {
        perror("fcntl");
        exit(2);
    }
    write(fd, "ABC ", 4);
    write(fd_dup, "745\n", 4);
    close(fd);
    close(fd_dup);
    return 0;
}

/*  
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ gcc 11c.c -o 11c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ ./11c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ ls
    11a  11a.c  11b  11b.c  11c  11c.c  test_dup2.txt  test_dup.txt  test_fcntl.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q11$ cat test_fcntl.txt
    ABC 745
================================================================================================================
*/