/*  
================================================================================================================
Name: 30.c
Author: Suchir Okram
Description: Write a program to run a script at a specific time using a Daemon process.
Date: 7th Sep, 2025
================================================================================================================
*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/stat.h>
#include<time.h>
int main() {
    pid_t pid, sid;
    pid= fork();
    if(pid<0) exit(EXIT_FAILURE);
    if(pid>0) exit(EXIT_SUCCESS);

    sid = setsid();
    if (sid<0) exit(EXIT_FAILURE);

    if ((chdir("/"))<0) exit(EXIT_FAILURE);

    umask(0);
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    // Daemon main work
    int target_hour= 21;
    int target_min= 55;
    while(1) {
        time_t now= time(NULL);
        struct tm *t= localtime(&now);
        if(t->tm_hour==target_hour && t->tm_min==target_min) {
            system("/home/suchir-okram/Documents/handsOnList1/q30/myscript.sh");
            sleep(60);
        }
        sleep(30);
    }
    exit(EXIT_SUCCESS);
}


/* 
================================================================================================================
SAMPLE OUTPUT:
    1. myscript.sh:
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q30$ ./myscript.sh
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q30$ cat /home/suchir-okram/scriptlog.txt
        Hello Suchir! The script ran at Sun Sep  7 09:39:01 PM IST 2025
        Hello Suchir! The script ran at Sun Sep  7 09:43:48 PM IST 2025
    
    2. Daemon runs myscript.sh when system clock hits 21:55:
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q30$ gcc 30.c -o 30
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q30$ ./30
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q30$ ./myscript.sh
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q30$ cat /home/suchir-okram/scriptlog.txt
        Hello Suchir! The script ran at Sun Sep  7 09:39:01 PM IST 2025
        Hello Suchir! The script ran at Sun Sep  7 09:43:48 PM IST 2025
        Hello Suchir! The script ran at Sun Sep  7 09:55:00 PM IST 2025
        Hello Suchir! The script ran at Sun Sep  7 09:55:53 PM IST 2025
================================================================================================================
*/