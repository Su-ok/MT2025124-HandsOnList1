/*  
================================================================================================================
Name: 17.c
Author: Suchir Okram
Description: Write a program to simulate online ticket reservation. Implement write lock
                Write a program to open a file, store a ticket number and exit. Write a separate program, to
                open the file, implement write lock, read the ticket number, increment the number and print
                the new ticket number then close the file.
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
int main() {
    int fd;
    int tckt;
    struct flock lck;
    fd=open("ticket.txt", O_RDWR);
    if(fd<0) {
        perror("open");
        exit(1);
    }

    lck.l_type=F_WRLCK;
    lck.l_whence=SEEK_SET;
    lck.l_start=0;
    lck.l_len=0;
    lck.l_pid=getpid();

    if(fcntl(fd, F_SETLKW, &lck)==-1) {
        perror("lock");
        close(fd);
        exit(1);
    }

    lseek(fd, 0, SEEK_SET);
    if(read(fd, &tckt, sizeof(tckt))!=sizeof(tckt)) {
        perror("read");
        close(fd);
        exit(1);
    }
    tckt++;
    printf("Your ticket number: %d\n", tckt);

    lseek(fd, 0, SEEK_SET);
    if(write(fd, &tckt, sizeof(tckt))!=sizeof(tckt)) {
        perror("write");
        close(fd);
        exit(1);
    }

    lck.l_type=F_UNLCK;
    if(fcntl(fd, F_SETLK, &lck)==-1) {
        perror("fcntl-unlocking");
        close(fd);
        exit(1);
    }

    close(fd);
    return 0;
}
/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ gcc 17_store_tckt.c -o store
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ ./store
    Ticket file initialized with ticket number 0
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ gcc 17_reserve_tckt.c -o reserve
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ ./reserve
    Your ticket number: 1
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ ./reserve
    Your ticket number: 2
================================================================================================================
*/