/*  
================================================================================================================
Name: 13.c
Author: Suchir Okram
Description: Write a program to wait for a STDIN for 10 seconds using select. 
                Write a proper print statement to verify whether the data is available within 10 seconds or not (check in $man 2 select).
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/select.h>
int main() {
    fd_set rd_fds;
    struct timeval tv;
    int retval;

    FD_ZERO(&rd_fds);
    FD_SET(STDIN_FILENO, &rd_fds);
    tv.tv_sec=10;
    tv.tv_usec=0;
    printf("Waiting for input on STDIN for 10 seconds.\n");
    fflush(stdout);

    retval=select(STDIN_FILENO+1, &rd_fds, NULL, NULL, &tv);
    if(retval==-1) {
        perror("select()");
        exit(EXIT_FAILURE);
    }
    else if(retval==0) {
        printf("No data within 10 seconds --> timeout\n");
    }
    else {
        if(FD_ISSET(STDIN_FILENO, &rd_fds)) {
            printf("Data available on STDIN. Reading it now.\n");
            char buf[1024];
            ssize_t n=read(STDIN_FILENO, buf, sizeof(buf)-1);
            if(n>0) {
                buf[n]='\0';
                printf("You entered: %s\n", buf);
            }
            else {
                printf("No data read (EOF or error)\n");
            }
        }
    }
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q13$ gcc 13.c -o 13
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q13$ ./13
    Waiting for input on STDIN for 10 seconds.
    Software Systems
    Data available on STDIN. Reading it now.
    You entered: Software Systems

    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q13$ ./13
    Waiting for input on STDIN for 10 seconds.
    No data within 10 seconds --> timeout
================================================================================================================
*/