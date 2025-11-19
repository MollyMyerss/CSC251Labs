Brief explanation of the lab:
This code implement's Conway's problem using three concurrent processes: producer, squash, and printer.
Here we took a text file called "conway.txt" and used those processes to read, transform, and print the
contents of the text file back to the terminal. The Producer process reads the file line by line and takes
the characters on that line and sends them through a shared one character buffer and inserts <EOLN> after
each line. The squash process reads those characters from the first buffer and replaces every "##" with a "*"
but leaves the other characters unchanged. The Printer process reads the new string and prints it so each new
line has 25 characters.

Compile instruction: cc MYERS_MOLLY_Lab5.c -lezipcv2
execution instruction: ./a.out

Identify the critical sections of the problem:
There are 4 important critical sections in this code.
1. When the producer is writing to buff1
    P(sem_empty1);
    P(mutex1);
    *buff1 = c;
    V(mutex1);
    V(sem_full1);

2. When squash is reading from buff1
    P(sem_full1);
    P(mutex1);
    char c = *buff1;
    V(mutex1);
    V(sem_empty1);

3. When squash is writing to buff2
    P(sem_empty2);
    P(mutex2);
    *buff2 = c;
    V(mutex2);
    V(sem_full2);

4. When printer is reading from buff2
    P(sem_full2);
    P(mutex2);
    char c = *buff2;
    V(mutex2);
    V(sem_empty2);
