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
    int tckt=0;
    fd=open("ticket.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);
    if(fd<0) {
        perror("open");
        exit(1);
    }

    if(write(fd, &tckt, sizeof(tckt))!=sizeof(tckt)) {
        perror("write");
        close(fd);
        exit(1);
    }
    printf("Ticket file initialized with ticket number %d\n", tckt);
    close(fd);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ gcc 17_store_tckt.c -o store
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q17$ ./store
    Ticket file initialized with ticket number 0
================================================================================================================
*/