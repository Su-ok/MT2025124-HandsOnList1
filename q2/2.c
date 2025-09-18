/*  
====================================================================================================
Name: 2.c
Author: Suchir Okram
Description: Write a simple program to execute in an infinite loop at the background. 
                Go to /proc directory and identify all the process related information in 
                the corresponding proc directory
Date: 6th Sep, 2025
====================================================================================================
*/

#include<stdio.h>
#include<unistd.h>

int main() {
    while(1) {
        printf("Running process with Process ID: %d\n", getpid());
        sleep(60);
    }
}

/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q2$ gcc 2.c -o 2
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q2$ ./2 &
    [1] 11394
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q2$ Running process with Process ID: 11394
    cd /proc/11394
    suchir-okram@Suchir-OMEN:/proc/11394$ ls
    arch_status         fdinfo             ns             smaps_rollup
    attr                gid_map            numa_maps      stack
    autogroup           io                 oom_adj        stat
    auxv                ksm_merging_pages  oom_score      statm
    cgroup              ksm_stat           oom_score_adj  status
    clear_refs          latency            pagemap        syscall
    cmdline             limits             patch_state    task
    comm                loginuid           personality    timens_offsets
    coredump_filter     map_files          projid_map     timers
    cpu_resctrl_groups  maps               root           timerslack_ns
    cpuset              mem                sched          uid_map
    cwd                 mountinfo          schedstat      wchan
    environ             mounts             sessionid
    exe                 mountstats         setgroups
    fd                  net                smaps
    
    suchir-okram@Suchir-OMEN:/proc/11394$ cat cmdline
    ./2suchir-okram@Suchir-OMEN:/proc/11394$ ls -l exe
    lrwxrwxrwx 1 suchir-okram suchir-okram 0 Sep  6 17:02 exe -> /home/suchir-okram/Documents/handsOnList1/q2/2
    suchir-okram@Suchir-OMEN:/proc/11394$ cd ..
    suchir-okram@Suchir-OMEN:/proc$ kill 11394
================================================================================================================
*/