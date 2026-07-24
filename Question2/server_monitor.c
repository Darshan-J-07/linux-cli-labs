#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("Child Process (PID: %d) handling request...\n", getpid());
        while(1) { sleep(1); } 
    } else {
        printf("Parent (PID: %d) monitoring child...\n", getpid());
        sleep(3); 
        
        printf("Child is unresponsive. Terminating...\n");
        kill(pid, SIGKILL); 
        
        waitpid(pid, NULL, 0); 
        printf("Child process successfully terminated and cleaned up.\n");
    }
    return 0;
}