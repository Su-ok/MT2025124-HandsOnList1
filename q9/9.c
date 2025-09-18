/*  
================================================================================================================
Name: 9.c
Author: Suchir Okram
Description: Write a program to print the following information about a given file.
                a. inode
                b. number of hard links
                c. uid
                d. gid
                e. size
                f. block size
                g. number of blocks
                h. time of last access
                i. time of last modification
                j. time of last change
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<sys/stat.h>
#include<unistd.h>
#include<time.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr,"Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    struct stat sb;

    if (stat(argv[1], &sb) == -1) {
        perror("stat");
        exit(2);
    }

    printf("File: %s\n", argv[1]);
    printf("a. Inode number: %ld\n", (long) sb.st_ino);
    printf("b. Number of hard links: %ld\n", (long) sb.st_nlink);
    printf("c. UID: %d\n", sb.st_uid);
    printf("d. GID: %d\n", sb.st_gid);
    printf("e. Size: %ld bytes\n", (long) sb.st_size);
    printf("f. Block size (I/O block): %ld bytes\n", (long) sb.st_blksize);
    printf("g. Number of blocks: %ld\n", (long) sb.st_blocks);
    printf("h. Time of last access: %s", ctime(&sb.st_atime));
    printf("i. Time of last modification: %s", ctime(&sb.st_mtime));
    printf("j. Time of last change:%s", ctime(&sb.st_ctime));

    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q9$ gcc 9.c -o 9
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q9$ ./9 ~/Documents/commontext.txt
    File: /home/suchir-okram/Documents/commontext.txt
    a. Inode number: 5383515
    b. Number of hard links: 1
    c. UID: 1000
    d. GID: 1000
    e. Size: 130 bytes
    f. Block size (I/O block): 4096 bytes
    g. Number of blocks: 8
    h. Time of last access: Sat Sep  6 19:03:11 2025
    i. Time of last modification: Sat Sep  6 19:02:23 2025
    j. Time of last change:Sat Sep  6 19:02:23 2025
================================================================================================================
*/
