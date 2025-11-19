NAME: Molly Myers
CSC-251 - Lab 4

Explanation:
For this lab we were asked to try to solve the producer-consumer problem using processes, EZIPC shared
memory, and EZIPC semaphores. We needed to make sure only one process was in the critical section and
using shared resources at one time. We were asked to have producers insert characters into a finite buffer
and consumers remove characters from the buffer while making sure that producers block when the buffer is 
full and consumers needed to block when buffer is empty. 
Ultimately we needed each proc ess to print actions like [Producer 0] -> 'A' and [Consumer 2] <- 'A' and
have the parent process handle Ctrl-C and clean up all resources. 

Compile & execution instructions, if any: 
To compile: cc MYERS_MOLLY_Lab4.c -lezipcv2
To Run: ./a.out
