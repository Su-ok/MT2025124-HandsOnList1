/*  
====================================================================================================
Name: 1a.c
Author: Suchir Okram
Description: Create the following types of a files using (i) shell command (ii) system call
                a. soft link (symlink system call)
Date: 6th Sep, 2025 
====================================================================================================
*/

#include<unistd.h>
#include<stdio.h>
int main() {
    const char *original="original.txt";
    FILE *fp=fopen(original, "w");
    if(fp) {
        fputs("Hello IIITB\n", fp);
        fclose(fp);
    }
    symlink("original.txt", "softlink.txt");
    return 0;
}

/*
====================================================================================================
SAMPLE OUTPUT (shell command):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ touch original.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ls
    code  original.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ echo "Hello IIITB" > original.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ln -s original.txt softlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ls
    code  original.txt  softlink.txt         
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ cat softlink.txt
    Hello IIITB                                                                                                                                                                                                                                                                                                           

SAMPLE OUTPUT (system call):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ gcc 1a.c -o 1a
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ls
    1a  1a.c  1b.c  1c.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ./1a
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ls
    1a  1a.c  1b.c  1c.c  original.txt  softlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ cat softlink.txt
    Hello IIITB
====================================================================================================
*/