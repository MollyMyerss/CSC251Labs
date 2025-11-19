#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <ezipcv2.h>

#define BUFFER_SIZE 10
#define NUM_PRODUCERS 5
#define NUM_CONSUMERS 5

typedef struct {
    char buff[BUFFER_SIZE];
    int in;
    int out;
} SharedMem;

static SharedMem *sharedMem = NULL;
static int empty;
static int full;
static int mutex;
static pid_t children[NUM_PRODUCERS + NUM_CONSUMERS];
static int num_children = 0;
static pid_t parent_pid;

static void cleanup(int sig) {
    printf("Terminating.\n");
    for (int i = 0; i < NUM_PRODUCERS + NUM_CONSUMERS; i++) {
        kill(children[i], SIGKILL);
    }
    _exit(0);
}
int main(){
    parent_pid = getpid();
    SETUP();
    signal(SIGINT, cleanup);
    sharedMem = (SharedMem *)SHARED_MEMORY(sizeof(SharedMem));
    if(sharedMem == NULL){
        perror("shared mem");
        return 1;
    }
    sharedMem->in = 0;
    sharedMem->out = 0;
    empty = SEMAPHORE(SEM_CNT, BUFFER_SIZE);
    full = SEMAPHORE(SEM_CNT, 0);
    mutex = SEMAPHORE(SEM_BIN, 1);
    // start producer process
    for(int p = 0; p < NUM_PRODUCERS; p++){
        pid_t pid = fork();
        if(pid == 0){
            signal(SIGINT, SIG_IGN);
            char item = 'A' + p;
            while(1){
                usleep(500000);
                P(empty);
                P(mutex);
                sharedMem->buff[sharedMem-> in] = item;
                sharedMem->in = (sharedMem-> in + 1) % BUFFER_SIZE;
                printf("[Producer %d] -> '%c'\n", p, item);
                fflush(stdout);
                V(mutex);
                V(full);
            }
            exit(0);
        }
        children[num_children++] = pid;
    }
    //start consumer process
    for(int c = 0; c < NUM_CONSUMERS; c++){
        pid_t pid = fork();
        if(pid == 0){
            signal(SIGINT, SIG_IGN);
            while(1){
                usleep(500000);
                P(full);
                P(mutex);
                char item = sharedMem ->buff[sharedMem-> out];
                sharedMem->out = (sharedMem->out + 1) % BUFFER_SIZE;
                printf("[Consumer %d] <- '%c'\n", c, item);
                fflush(stdout);
                V(mutex);
                V(empty);
            }
            exit(0);
        }
        children[num_children++] = pid;
    }
    //wait for signals
    while(1){
        pause();
    }
    return 0;
}