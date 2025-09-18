/*  
================================================================================================================
Name: 8.c
Author: Suchir Okram
Description: Write a program to open a file in read only mode, read line by line and display each line as it is read.
                Close the file when end of file is reached.
Date: 6th Sep, 2025
================================================================================================================    
*/

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        const char msg[] = "Usage: ./8 <filename>\n";
        write(STDERR_FILENO, msg, sizeof(msg) - 1);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd< 0) {
        perror("open");
        exit(2);
    }

    char buf[BUF_SIZE];
    ssize_t n;
    size_t i;

    char line[BUF_SIZE];
    size_t line_len = 0;

    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        for (i = 0; i < (size_t)n; i++) {
            line[line_len++] = buf[i];

            if (buf[i] == '\n') {
                write(STDOUT_FILENO, line, line_len);
                line_len = 0;
            }
        }
    }

    if (line_len > 0) {
        write(STDOUT_FILENO, line, line_len);
    }

    if (n < 0) {
        perror("read");
        close(fd);
        exit(3);
    }

    close(fd);
    return 0;
}

/*
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q8$ gcc 8.c -o 8
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q8$ cat ~/Documents/commontext.txt
    The quick brown fox jumped over the lazy dog.
    The lazy dog jumped over the quick brown fox happily.
    Both lived happily ever after.suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q8$ ./8 ~/Documents/commontext.txt
    The quick brown fox jumped over the lazy dog.
    The lazy dog jumped over the quick brown fox happily.
    Both lived happily ever after.
================================================================================================================    
*/
