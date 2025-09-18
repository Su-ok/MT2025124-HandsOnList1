/*  
================================================================================================================
Name: 5.c
    Author: Suchir Okram
    Description: Write a program to create five new files with infinite loop. Execute the program in the background
                    and check the file descriptor table at /proc/pid/fd.
    Date: 6th Sep, 2025
================================================================================================================    
*/
#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>

int main() {
    int fd[5];
    const char* files[]={"f1.txt", "f2.txt", "f3.txt", "f4.txt", "f5.txt"};

    for(int i=0; i<5; i++) {
        fd[i]=creat(files[i], 0644);
        if(fd[i]==-1) {
            perror("creat");
            return 1;
        }
        printf("Created %s successfully with FD: %d\n", files[i], fd[i]);

    }

    while(1) {
        sleep(60);
    }

    return 0;
}

/*
================================================================================================================
SAMPLE OUTPUT:
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q5$ gcc 5.c -o 5
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q5$ ./5 &
    [1] 12223
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q5$ Created f1.txt successfully with FD: 3
    Created f2.txt successfully with FD: 4
    Created f3.txt successfully with FD: 5
    Created f4.txt successfully with FD: 6
    Created f5.txt successfully with FD: 7
    cd /proc/12223/fd
    suchir-okram@Suchir-OMEN:/proc/12223/fd$ ls -l
    total 0
    lrwx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 0 -> /dev/pts/0
    lrwx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 1 -> /dev/pts/0
    lrwx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 2 -> /dev/pts/0
    l-wx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 3 -> /home/suchir-okram/Documents/handsOnList1/q5/f1.txt
    l-wx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 4 -> /home/suchir-okram/Documents/handsOnList1/q5/f2.txt
    l-wx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 5 -> /home/suchir-okram/Documents/handsOnList1/q5/f3.txt
    l-wx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 6 -> /home/suchir-okram/Documents/handsOnList1/q5/f4.txt
    l-wx------ 1 suchir-okram suchir-okram 64 Sep  6 17:47 7 -> /home/suchir-okram/Documents/handsOnList1/q5/f5.txt
    suchir-okram@Suchir-OMEN:/proc/12223/fd$ cd ../..
    suchir-okram@Suchir-OMEN:/proc$ kill 12223
================================================================================================================
*/
