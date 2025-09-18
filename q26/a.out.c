/*  
================================================================================================================
Name: a.out.c
Author: Suchir Okram
Description: Write a program to execute an executable program.
                a. use some executable program
                b. pass some input to an executable program. (for example execute an executable of $./a.out name)
Date: 6th Sep, 2025
================================================================================================================
*/
#include <stdio.h>
int main(int argc, char *argv[]) {
    if(argc > 1)
        printf("Hello, %s!\n", argv[1]);
    else
        printf("No name given!\n");
    return 0;
}
/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q26$ gcc 26.c -o 26
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q26$ gcc a.out.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q26$ ls
    26  26.c  a.out  a.out.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q26$ ./26
    Hello, Suchir Okram!
================================================================================================================
*/