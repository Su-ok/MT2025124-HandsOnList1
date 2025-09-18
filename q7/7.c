/*  
================================================================================================================
Name: 7.c
Author: Suchir Okram
Description: Write a program to copy file1 into file2 ($cp file1 file2).
Date: 6th Sep, 2025
================================================================================================================    
*/

#include<unistd.h>
#include<fcntl.h>
#include<sys/stat.h>
#include<errno.h>
#include<stdio.h>
#include<stdlib.h>
#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
    if(argc!=3) {
        const char msg[]="Usage: cp <source> <destination>\n";
        write(STDERR_FILENO, msg, sizeof(msg)-1);
        exit(1);
    }

    int src=open(argv[1], O_RDONLY);
    if(src<0) {
        perror("open source");
        exit(2);
    }
    int dst=open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(dst<0) {
        perror("open destination");
        close(src);
        exit(3);
    }

    char buf[BUF_SIZE];
    ssize_t n;
    while((n=read(src, buf, sizeof(buf)))>0) {
        ssize_t written=0;
        while(written <n) {
            ssize_t w=write(dst, buf+written, n-written);
            if(w<0) {
                perror("write");
                close(src);
                exit(4);
            }
            written+=w;
        }
    }
    if(n<0) {
        perror("read");
        close(src);
        close(dst);
        exit(5);
    }

    close(src);
    close(dst);
    return 0;
}

/*
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q7$ gcc 7.c -o 7
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q7$ ./7 file1.txt file2.txt
    open source: No such file or directory
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q7$ cat ~/Documents/handsOnList1/q1/original.txt
    Hello IIITB
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q7$ ./7 ~/Documents/handsOnList1/q1/original.txt file2.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q7$ cat file2.txt
    Hello IIITB
================================================================================================================
*/
