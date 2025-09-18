/*  
================================================================================================================
Name: 28.c
Author: Suchir Okram
Description: Write a program to get maximum and minimum real time priority.
Date: 7th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
#include<sched.h>
int main(){
	int maxPrio,minPrio;
	if((maxPrio= sched_get_priority_max(SCHED_RR))==-1){
		perror("Error while getting Max Priority\n");
		return 0;
	}
	printf("Max Priority: %d\n",maxPrio);

	if((minPrio= sched_get_priority_min(SCHED_RR))==-1){
		perror("Error while getting Min Priority\n");
		return 0;
	}
	printf("Min Priority: %d\n",minPrio);
	return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT: 
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q28$ gcc 28.c -o 28
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q28$ ls
    28  28.c
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q28$ ./28
    Max Priority: 99
    Min Priority: 1
================================================================================================================
*/