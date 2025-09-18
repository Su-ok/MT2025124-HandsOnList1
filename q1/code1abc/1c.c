/*  
====================================================================================================
Name: 1c.c
Author: Suchir Okram
Description: Create the following types of a files using (i) shell command (ii) system call
                a. FIFO (mkfifo Library Function or mknod system call)
Date: 6th Sep, 2025 
====================================================================================================
*/

// #define _GNU_SOURCE
// #define _XOPEN_SOURCE 500
#include<sys/stat.h>
#include<sys/types.h>
int main() {
    // mknod("myfifo", S_IFIFO | 0666, 0);
    mkfifo("myfifo", 0666);
    return 0;
}

/*
====================================================================================================
SAMPLE OUTPUT (shell command):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ mkfifo myfifo
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ls
    code  hardlink.txt  myfifo  original.txt  softlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ls -l myfifo
    prw-rw-r-- 1 suchir-okram suchir-okram 0 Sep  6 07:58 myfifo

SAMPLE OUTPUT (system call): 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ gcc 1c.c -o 1c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ./1c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ls
    1a  1a.c  1b  1b.c  1c  1c.c  hardlink.txt  myfifo  original.txt  softlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ls -l myfifo
    prw-rw-r-- 1 suchir-okram suchir-okram 0 Sep  6 12:51 myfifo
====================================================================================================
*/