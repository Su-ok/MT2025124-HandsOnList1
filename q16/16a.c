/*  
================================================================================================================
Name: 16a.c
Author: Suchir Okram
Description: Write a program to perform mandatory locking. 
                a. Implement write lock
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>

int main() {
    int fd;
    struct flock lck;
    fd=open("lckfile.txt", O_RDWR|O_CREAT, 0664);
    if(fd<0) {
        perror("open");
        exit(1);
    }

    lck.l_type=F_WRLCK;
    lck.l_whence=SEEK_SET;
    lck.l_start=0;
    lck.l_len=0;
    lck.l_pid=getpid();
    printf("Attempt to acquire write lock.\n");

    if(fcntl(fd, F_SETLKW, &lck)==-1) {
        perror("fcntl-locking");
        close(fd);
        exit(2);
    }
    printf("Write lock acquired. Press Enter to release.\n");
    getchar();

    lck.l_type=F_UNLCK;
    if(fcntl(fd, F_SETLK, &lck)==-1) {
        perror("fcntl-unlocking");
        close(fd);
        exit(3);
    }
    printf("Lock is released.\n");
    close(fd);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    Terminal 1 (Acquiring Write lock):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ gcc 16a.c -o 16a
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ touch lckfile.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ chmod g+s,g-x lckfile.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16a
    Attempt to acquire write lock.
    Write lock acquired. Press Enter to release.

    Terminal 2 (after acquiring Write lock in Terminal 1, before lock release):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16a
    Attempt to acquire write lock.

    Terminal 1 (after releasing Write lock -> by pressing Enter):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16a
    Attempt to acquire write lock.
    Write lock acquired. Press Enter to release.

    Lock is released.

    Terminal 2 (after releasing Write lock in Terminal 1):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16a
    Attempt to acquire write lock.
    Write lock acquired. Press Enter to release.
================================================================================================================
*/