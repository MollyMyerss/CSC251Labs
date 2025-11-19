#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ezipcv2.h>

#define CardSize 20
#define LineSize 25
#define EOF_CHAR '\0'

static const char EOLN_STR[] = "<EOLN>";

int sem_empty1;
int sem_full1;
char *buff1;

int sem_empty2;
int sem_full2;
char *buff2;

int mutex1;
int mutex2;

void producer(void){
    FILE *fp = fopen("conway.txt", "r");
    if(!fp){
        perror("Producer: can't open conway.txt");
        _exit(1);
    }
    char line[CardSize + 2];
    char card[CardSize];
    while(fgets(line, sizeof(line), fp) != NULL){
        int len = 0;
        while(len < CardSize && line[len] != '\0' && line[len] != '\n'){
            card[len] = line[len];
            len++;
        }
        for(int i = 0; i < len; i++){
            char c = card[i];
            P(sem_empty1);
            P(mutex1);
            *buff1 = c;
            V(mutex1);
            V(sem_full1);
        }
        for (int i = 0; EOLN_STR[i] != '\0'; i++){
            char c = EOLN_STR[i];
            P(sem_empty1);
            P(mutex1);
            *buff1 = c;
            V(mutex1);
            V(sem_full1);
        }
    }
    fclose(fp);
    P(sem_empty1);
    P(mutex1);
    *buff1 = EOF_CHAR;
    V(mutex1);
    V(sem_full1);
    _exit(0);
}

void squash(void){
    char prev;
    int haveprev = 0;
    while(1){
        P(sem_full1);
        P(mutex1);
        char c = *buff1;
        V(mutex1);
        V(sem_empty1);
        if(c == EOF_CHAR){
            if(haveprev){
                P(sem_empty2);
                P(mutex2);
                *buff2 = prev;
                V(mutex2);
                V(sem_full2);
                haveprev = 0;
            }
            P(sem_empty2);
            P(mutex2);
            *buff2 = EOF_CHAR;
            V(mutex2);
            V(sem_full2);
            break;
        }
        if(!haveprev){
            prev = c;
            haveprev = 1;
            continue;
        }
        if(prev == '#' && c == '#') {
            P(sem_empty2);
            P(mutex2);
            *buff2 = '*';
            V(mutex2);
            V(sem_full2);
            haveprev = 0;
        }
        else{
            P(sem_empty2);
            P(mutex2);
            *buff2 = prev;
            V(mutex2);
            V(sem_full2);
            prev = c;
            haveprev = 1;
        }
    }
    _exit(0);
}

void printer(void){
    char line[LineSize + 1];
    int index = 0;
    while(1){
        P(sem_full2);
        P(mutex2);
        char c = *buff2;
        V(mutex2);
        V(sem_empty2);
        if(c == EOF_CHAR){
            if(index > 0){
                line[index] = '\0';
                printf("%s\n", line);
            }
            break;
        }
        line[index++] = c;
        if(index == LineSize){
            line[index] = '\0';
            printf("%s\n", line);
            index = 0;
        }
    }
    _exit(0);
}

int main(void){
    SETUP();
    mutex1 = SEMAPHORE(SEM_BIN, 1);
    mutex2 = SEMAPHORE(SEM_BIN, 1);
    sem_empty1 = SEMAPHORE(SEM_BIN, 1);
    sem_full1 = SEMAPHORE(SEM_BIN, 0);
    buff1 = (char *)SHARED_MEMORY(1);
    sem_empty2 = SEMAPHORE(SEM_BIN, 1);
    sem_full2 = SEMAPHORE(SEM_BIN, 0);
    buff2 = (char *)SHARED_MEMORY(1);
    int pid1 = fork();
    if(pid1 == 0){
        producer();
        return 0;
    }
    int pid2 = fork();
    if(pid2 == 0){
        squash();
        return 0;
    }
    int pid3 = fork();
    if(pid3 == 0){
        printer();
        return 0;
    }
    wait(NULL);
    wait(NULL);
    wait(NULL);
    return 0;
}