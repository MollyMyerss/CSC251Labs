#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>
#include <sys/time.h>
#include <stdlib.h>

static double total_elapsed (struct timeval start, struct timeval end){
    return (end.tv_sec - start.tv_sec) * 1000000.0 + (end.tv_usec - start.tv_usec);
}

int foo(){
    return 10;
}

int main(void){
    struct timeval start;
    struct timeval end;
    const int T = 800000;
    int i;

    double elapsed_time;
    double total_elapsed_time;
    double average_T;

    double base;
    {
        struct timeval a;
        struct timeval b;
        double sum = 0.0;
        int iterations = 500;
        for(int k = 0; k < iterations; k++){
            gettimeofday(&a, NULL);
            gettimeofday(&b, NULL);
            sum += (b.tv_sec - a.tv_sec) * 1000000.0 + (b.tv_usec - a.tv_usec);
        }
        base = sum / (double) iterations;
    }

    //getuid( )
    total_elapsed_time = 0.0;
    for(i = 0; i < T; i++) {
        gettimeofday(&start, NULL);
        getuid();
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for getuid(): %f us\n", average_T);

    // getpid()
    total_elapsed_time = 0.0;
    for(i = 0; i < T; i++) {
        gettimeofday(&start, NULL);
        getpid();
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for getpid(): %f us\n", average_T);

    //getppid()
    total_elapsed_time = 0.0;
    for(i = 0; i < T; i++) {
        gettimeofday(&start, NULL);
        getppid();
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for getppid(): %f us\n", average_T);

    //getcwd( )
    total_elapsed_time = 0.0;
    char buffer[80];
    for(i = 0; i < T; i++) {
        gettimeofday(&start, NULL);
        getcwd(buffer, sizeof(buffer));
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for getcwd(): %f us\n", average_T);

    //write( )
    total_elapsed_time = 0.0;
    int filedescript_Write = open("out_a.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    for(i = 0; i < T; i++) {
        gettimeofday(&start, NULL);
        write(filedescript_Write, buffer, sizeof(buffer));
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for write(): %f us\n", average_T);

    //read ( )
    total_elapsed_time = 0.0;
    int filedescript_Read = open("out_a.txt", O_RDONLY, 0);
    for(i = 0; i < T; i++) {
        lseek(filedescript_Read, 0, SEEK_SET);
        gettimeofday(&start, NULL);
        read(filedescript_Read, buffer, sizeof(buffer));
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for read(): %f us\n", average_T);

    //close()
    total_elapsed_time = 0.0;
    for(i = 0; i < T; i++) {
        int filedesript_temp;
        filedesript_temp = open("temp.txt", O_RDONLY | O_CREAT, 0644);
        gettimeofday(&start, NULL);
        close(filedesript_temp);
        gettimeofday(&end, NULL);
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for close(): %f us\n", average_T);

    //function foo ( )
    int return_val;
    total_elapsed_time = 0.0;
    for(i = 0; i < T; i++) {
        gettimeofday(&start, NULL);
        return_val = foo();
        gettimeofday(&end, NULL);
        (void)return_val;
        elapsed_time = total_elapsed(start,end) - base;
        if (elapsed_time < 0){
            elapsed_time = 0;
        }
        total_elapsed_time += elapsed_time;
    }
    average_T = (total_elapsed_time / T);
    printf("Cost for function foo(): %f us\n", average_T);

    //exit()
    total_elapsed_time = 0.0;
    for(i = 0; i < 3000; i++) {
        gettimeofday(&start, NULL);
        pid_t p = fork();
        if (p == 0) {
            _exit(0);
        }
        else if (p > 0) {
            int status = 0;
            if(waitpid(p, &status, 0) == -1){
                perror("Waitpid error");
                break;
            }
            gettimeofday(&end, NULL);
            elapsed_time = total_elapsed(start,end) - base;
            if (elapsed_time < 0){
                elapsed_time = 0;
            }
            total_elapsed_time += elapsed_time;
        }
        else{
            perror("Fork error");
            continue;
        }
    }
    average_T = (total_elapsed_time / 3000);
    printf("Cost for exit(): %f us\n", average_T);
    printf("Cost for exit() = Cost for exit + fork + wait()\n");

    close(filedescript_Read);
    close(filedescript_Write);
    return 0;
}


