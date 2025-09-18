/*  
================================================================================================================
Name: 16b.c
Author: Suchir Okram
Description: Write a program to perform mandatory locking. 
                b. Implement read lock
Date: 6th Sep, 2025
================================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
int main() {
    int fd;
    struct flock lck;
    char choose;
    fd = open("lckfile.txt", O_RDWR | O_CREAT, 0664);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    lck.l_type = F_RDLCK;
    lck.l_whence = SEEK_SET;
    lck.l_start = 0; 
    lck.l_len = 0;   
    lck.l_pid = getpid();  
    printf("Attempt to acquire READ lock.\n");

    if (fcntl(fd, F_SETLKW, &lck)==-1) {
        perror("fcntl-locking");
        close(fd);
        exit(2);
    }
    printf("Read lock acquired. Press Enter to release.\n");
    getchar(); 

    lck.l_type = F_UNLCK;
    if (fcntl(fd, F_SETLK, &lck)==-1) {
        perror("fcntl-unlocking");
        close(fd);
        exit(3);
    }
    printf("Lock released.\n");
    close(fd);
    return 0;
}
/* 
================================================================================================================
SAMPLE OUTPUT:
    Terminal 1 (Acquiring Read lock):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ gcc 16b.c -o 16b
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16b
        Attempt to acquire READ lock.
        Read lock acquired. Press Enter to release.

    Terminal 2 (after acquiring Read lock in Terminal 1, trying to acquire 
                    Read lock before releasing Read lock in Terminal 1):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16b
        Attempt to acquire READ lock.
        Read lock acquired. Press Enter to release.

    *** After releasing read lock on both terminals.
        Acquired read lock in terminal 1
        Now trying to acquire write lock on terminal 2 ***    
    Terminal 2 (after acquiring Read lock in Terminal 1, trying to acquire 
                    Write lock before releasing Read lock in Terminal 1):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16a
        Attempt to acquire write lock.

    Terminal 1 (after releasing Readlock -> by pressing Enter):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16b
        Attempt to acquire READ lock.
        Read lock acquired. Press Enter to release.

        Lock released.

    Terminal 2 (after releasing Readlock in Terminal 1):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q16$ ./16a
        Attempt to acquire write lock.
        Write lock acquired. Press Enter to release.
================================================================================================================
*/