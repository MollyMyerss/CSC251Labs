#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

#define MAXL 500
#define MAXTOKENS 20
#define MAXARGS 4
#define HISTFILE ".myhistory"

void trim(char *x) {
    int i = 0;
    while (x[i] == ' ' || x[i] == '\t') i++;

    int j = strlen(x) - 1;
    while ((j > i) && (x[j] == ' ' || x[j] == '\t')) j--;

    int k = 0;
    while (i + k <= j) {
        x[k] = x[i + k];
        k++;
    }
    x[k] = '\0';
}

int checkforampersand(char *x){
    int l = strlen(x)-1;
    while(l >= 0 && (x[l] == ' ' || x[l] == '\t')) l--;
    if(l >= 0 && x[l] == '&'){
        x[l] = '\0';
        trim(x);
        return 1;
    }
    return 0;
}

void gethistorypath (char *buff, size_t s){
    const char *home = getenv("HOME");
    if (!home) home = ".";
    if(s == 0){
        return;
    }
    buff[0] = '\0';
    strcpy(buff, home);
    strcat(buff, "/");
    strcat(buff, HISTFILE);
}

void appendhistory(const char *line){
    if(!line || !*line) return;
    char path[300];
    gethistorypath(path,sizeof(path));
    FILE *fp = fopen(path, "a");
    if(!fp) return;
    fprintf(fp, "%s\n", line);
    fclose(fp);
}

void showhistory(int n){
    char path[300];
    gethistorypath(path,sizeof(path));
    FILE *fp = fopen(path, "r");
    if(!fp){
        printf("no history\n");
        return;
    }
    char line[1000][MAXL];
    int count = 0;
    while(fgets(line[count], sizeof(line[count]), fp)) {
        if (++count >= 1000) {
            break;
        }
    }
    fclose(fp);
    int start = (n > 0 && n < count) ? count - n : 0;
    for (int i = start; i < count; i++){
        printf(" %3d %s", i + 1, line[i]);
    }
}

void erasehistory(){
    char path[300];
    gethistorypath(path, sizeof(path));
    FILE *fp = fopen(path,"w");
    if(fp){
        fclose(fp);
    }
    printf("history has been cleared\n");
}

void splitline(char *input, char *argv[], int *argc){
    *argc = 0;
    char *token = strtok(input, " \t");
    while(token && *argc < MAXARGS - 1){
        argv[(*argc)++] = token;
        token = strtok(NULL, " \t");
    }
    argv[*argc] = NULL;
}

void handler(int sig){
    printf("Caught Signal %d\n", sig);
}

void runcommand(char *args[], int err){
    pid_t kid = fork();
    if(kid < 0){
        perror("fork");
        return;
    }
    if (kid == 0){
        signal(SIGINT, handler);
        execvp(args[0], args);
        perror("exec fail");
        exit(127);
    }
    if(!err){
        int st;
        waitpid(kid, &st, 0);
    }
}

void twopipe(char *a[], char *b[], int err){
    int fds[2];
    if(pipe(fds) < 0){
        perror("pipe");
        return;
    }
    pid_t pid1 = fork();
    if(pid1 == 0){
        dup2(fds[1], STDOUT_FILENO);
        close(fds[0]);
        close (fds[1]);
        execvp(a[0], a);
        perror("exec A");
        exit(1);
    }
    pid_t pid2 = fork();
    if(pid2 == 0){
        dup2(fds[0], STDIN_FILENO);
        close(fds[0]);
        close (fds[1]);
        execvp(b[0], b);
        perror("exec B");
        exit(1);
    }
    close(fds[0]);
    close(fds[1]);
    if(!err){
        waitpid(pid1, NULL, 0);
        waitpid(pid2, NULL, 0);
    }
}

void threepipe(char *a[], char *b[], char *c[], int err){
    int p1[2];
    int p2[2];
    pipe(p1);
    pipe(p2);

    pid_t pidA = fork();
    if(pidA == 0){
        dup2(p1[1], STDOUT_FILENO);
        close(p1[0]);
        close(p1[1]);
        close (p2[0]);
        close (p2[1]);
        execvp(a[0], a);
        perror("exec A");
        exit(1);
    }
    pid_t pidB = fork();
    if(pidB == 0){
        dup2(p1[0], STDIN_FILENO);
        dup2(p2[1], STDOUT_FILENO);
        close(p1[0]);
        close(p1[1]);
        close (p2[0]);
        close (p2[1]);
        execvp(b[0], b);
        perror("exec B");
        exit(1);
    }
    pid_t pidC = fork();
    if(pidC == 0){
        dup2(p2[0], STDIN_FILENO);
        close(p1[0]);
        close(p1[1]);
        close (p2[0]);
        close (p2[1]);
        execvp(c[0], c);
        perror("exec C");
        exit(1);
    }
    close(p1[0]);
    close(p1[1]);
    close(p2[0]);
    close(p2[1]);
    if(!err){
        waitpid(pidA, NULL, 0);
        waitpid(pidB, NULL, 0);
        waitpid(pidC, NULL, 0);
    }
}

int main() {
    signal(SIGINT, SIG_IGN);
    char line[MAXL];
    while (1) {
        printf("%% ");
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        char copy[MAXL];
        strncpy(copy, line, sizeof(copy));
        copy[sizeof(copy) - 1] = '\0';
        trim(line);
        if (!*line) {
            continue;
        }
        if (strcmp(line, "exit") == 0) {
            break;
        }
        int err = checkforampersand(line);
        if (!*line) {
            continue;
        }
        if (strncmp(line, "history", 7) == 0) {
            int n = 0;
            sscanf(line + 7, "%d", &n);
            showhistory(n);
            continue;
        } else if (strcmp(line, "erase history") == 0) {
            erasehistory();
            continue;
        }
        trim(copy);
        checkforampersand(copy);
        trim(copy);
        if (*copy) {
            appendhistory(copy);
        }
        char *parts[3] = {NULL};
        int count = 0;
        char *chunk = strtok(line, "|");
        while (chunk && count < 3) {
            trim(chunk);
            parts[count++] = chunk;
            chunk = strtok(NULL, "|");
        }

        char *args1[MAXARGS];
        char *args2[MAXARGS];
        char *args3[MAXARGS];
        int a1 = 0;
        int a2 = 0;
        int a3 = 0;
        if (count >= 1) splitline(parts[0], args1, &a1);
        if (count >= 2) splitline(parts[1], args2, &a2);
        if (count == 3) splitline(parts[2], args3, &a3);
        if(count == 1 && a1){
            runcommand(args1, err);
        }
        else if(count == 2 && a1 && a2){
            twopipe(args1, args2, err);
        }
        else if(count == 3 && a1 && a2 && a3){
            threepipe(args1, args2, args3, err);
        }
        else{
            fprintf(stderr, "bad command\n");
        }
    }
    return 0;
}