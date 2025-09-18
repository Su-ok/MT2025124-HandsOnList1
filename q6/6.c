/*  
================================================================================================================
Name: 6.c
Author: Suchir Okram
Description: Write a program to take input from STDIN and display on STDOUT. 
                Use only read/write system calls
Date: 6th Sep, 2025
================================================================================================================
*/

#include<unistd.h>
#include<errno.h>
#include<stddef.h>

static ssize_t write_all(int fd, const void *buf, size_t count) {
    const char *p = (const char *)buf;
    size_t left=count;
    while(left>0) {
        ssize_t n=write(fd,p,left);
        if(n<0) {
            if(errno==EINTR) continue;
            return -1;
        }
        p+=n;
        left-=(size_t)n;
    }
    return (size_t)count;
}

int main(void) {
    char buf[4096];

    for(;;) {
        ssize_t n=read(STDIN_FILENO, buf, sizeof buf);
        if(n<0) {
            if(errno==EINTR) continue;
            const char msg[]="read error\n";
            write_all(STDERR_FILENO, msg, sizeof msg-1);
            return 1;
        }
        if(n==0) break;
        if(write_all(STDOUT_FILENO, buf, (size_t)n)<0) {
            const char msg[]="write error\n";
            write_all(STDERR_FILENO, msg, sizeof msg-1);
            return 2;
        }
    }
    return 0;
}

/*
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q6$ gcc 6.c -o 6
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q6$ ./6
    The quick brown fox jumps over the lazy dog.
    The quick brown fox jumps over the lazy dog.
    Hello! Nice to meet you.           
    Hello! Nice to meet you.
================================================================================================================
*/