/*  
====================================================================================================
Name: 1b.c
Author: Suchir Okram
Description: Create the following types of a files using (i) shell command (ii) system call
                a. hard link (link system call)
Date: 6th Sep, 2025 
====================================================================================================
*/

#include<unistd.h>
int main() {
    const char *orig="/home/suchir-okram/Documents/handsOnList1/q1/code1abc/original.txt";
    link(orig, "hardlink.txt");
    return 0;
}

/*
====================================================================================================
SAMPLE OUTPUT (shell command):
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ln original.txt hardlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ ls
    code  hardlink.txt  original.txt  softlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1$ cat hardlink.txt
    Hello IIITB

SAMPLE OUTPUT (system call): 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ gcc 1b.c -o 1b
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ./1b
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ ls
    1a  1a.c  1b  1b.c  1c.c  hardlink.txt  original.txt  softlink.txt
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q1/code1abc$ cat hardlink.txt
    Hello IIITB
====================================================================================================    
*/