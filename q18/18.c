/*  
================================================================================================================
Name: 18.c
Author: Suchir Okram
Description: Write a program to perform Record locking.
                a. Implement write lock
                b. Implement read lock
                Create three records in a file. Whenever you access a particular record, first lock it then modify/access
                to avoid race condition.
Date: 6th Sep, 2025
================================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define FLNAME "rec.txt"
#define NO_OF_REC 3
#define REC_SIZ 50

void lock_record(int fd, int recno, short lck_type) {
    struct flock lck;
    lck.l_type = lck_type;
    lck.l_whence = SEEK_SET;
    lck.l_start = recno * REC_SIZ;
    lck.l_len = REC_SIZ;
    lck.l_pid = getpid();

    printf("Process %d: Attempt to acquire %s lock on rec %d.\n",
           getpid(),(lck_type == F_RDLCK ? "READ" : "WRITE"),
           recno);

    if (fcntl(fd, F_SETLKW, &lck) == -1) {
        perror("fcntl lock");
        exit(1);
    }

    printf("Process %d: %s lock acquired on rec %d.\n",
           getpid(),
           (lck_type == F_RDLCK ? "READ" : "WRITE"),
           recno);
}

void unlock_record(int fd, int recno) {
    struct flock lck;
    lck.l_type = F_UNLCK;
    lck.l_whence = SEEK_SET;
    lck.l_start = recno * REC_SIZ;
    lck.l_len = REC_SIZ;
    lck.l_pid = getpid();

    if (fcntl(fd, F_SETLK, &lck) == -1) {
        perror("fcntl unlock");
        exit(1);
    }
    printf("Process %d: Unlocked rec %d.\n", getpid(), recno);
}

int main() {
    int fd;
    char buf[REC_SIZ];
    int recno, option;

    fd = open(FLNAME, O_RDWR | O_CREAT, 0666);
    if (fd < 0) {
        perror("open");
        exit(1);
    }
    off_t filesize = lseek(fd, 0, SEEK_END);
    if (filesize == 0) {
        for (int i = 0; i < NO_OF_REC; i++) {
            snprintf(buf, sizeof(buf), "Rec %d: initial data\n", i);
            write(fd, buf, REC_SIZ);
        }
    }

    printf("Enter rec no. 0-%d: ", NO_OF_REC - 1);
    scanf("%d", &recno);

    printf("Choose Lock:\n1. Read Lock\n2. Write Lock\nOption: ");
    scanf("%d", &option);

    if (option == 1) {
        lock_record(fd, recno, F_RDLCK);

        lseek(fd, recno * REC_SIZ, SEEK_SET);
        read(fd, buf, REC_SIZ);
        printf("Process %d: Read data -> %s\n", getpid(), buf);
        sleep(5);
        unlock_record(fd, recno);
    }
    else if (option == 2) {
        lock_record(fd, recno, F_WRLCK);

        printf("Enter new data for rec %d: ", recno);
        getchar();
        fgets(buf, REC_SIZ, stdin);

        lseek(fd, recno * REC_SIZ, SEEK_SET);
        write(fd, buf, REC_SIZ);
        printf("Process %d: Wrote new data to rec %d.\n", getpid(), recno);
        sleep(5);
        unlock_record(fd, recno);
    } 
    else {
        printf("Invalid option.\n");
    }

    close(fd);
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:
    Terminal 1 (Write lock acuired on record no 0):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q18$ gcc 18.c
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q18$ ls
        18.c  a.out
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q18$ ./a.out
        Enter rec no. 0-2: 0
        Choose Lock:
        1. Read Lock
        2. Write Lock
        Option: 2
        Process 12492: Attempt to acquire WRITE lock on rec 0.
        Process 12492: WRITE lock acquired on rec 0.

    Terminal 2 (Attempt to acquire Read lock on record no 0 without releasing
                 Write lock in Terminal 1):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q18$ ./a.out
        Enter rec no. 0-2: 0
        Choose Lock:
        1. Read Lock
        2. Write Lock
        Option: 1
        Process 12528: Attempt to acquire READ lock on rec 0.
    
    Terminal 1 (Releasing Write lock on record no 0):
        suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q18$ ./a.out
        Enter rec no. 0-2: 0
        Choose Lock:
        1. Read Lock
        2. Write Lock
        Option: 2
        Process 12492: Attempt to acquire WRITE lock on rec 0.
        Process 12492: WRITE lock acquired on rec 0.
        Enter new data for rec 0: Hello IIITB. I am your student.
        Process 12492: Wrote new data to rec 0.
        Process 12492: Unlocked rec 0.

    Terminal 2 (Post Write lock release on terminal 1):
        Option: 1
        Process 12528: Attempt to acquire READ lock on rec 0.
        Process 12528: READ lock acquired on rec 0.
        Process 12528: Read data -> Hello IIITB. I am your student.

        Process 12528: Unlocked rec 0.
================================================================================================================
*/
