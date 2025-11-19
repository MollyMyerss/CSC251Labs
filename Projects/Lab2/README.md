Molly Myers
Lab 2
CSC251

to compile: cc MollyMyersLab2.c -o ar53
to run: ./ar53

This lab looks into the cost (execution time) of a simple function call (foo()) and system calls both simple and others that cost more.
There are simple functions calls like foo() where it is running entirely in the user space -- because there is no kernel transition
it is quick and is cheap.
For system calls we see simple ones like getpid() which is a call that is simply asking the OS system what the id code is. This is cheap because it
doesn't need to use a full kernel trap.
While something like getcwd() is much more expensive as it needs to enter the kernel and assembles the full working directory path string. So,
this is more expensive than something like getpid().
Then, you have calls like exit() in this lab where the cost is the sum of the cost to create a child (fork()), the cost of the child exiting (_exit(0)),
and the cost of the parent waiting for the child to finish and then recording its status (waitpid()). waitpid() involves scheduling and a couple context
switches so this ends up being a very expensive system call.

Looked up which file permission code to use to let the owner read and write while everyone else can just read
also used https://linux.die.net/man/2/gettimeofday

