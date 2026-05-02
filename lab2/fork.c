#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    // Create a new process
    pid = fork();

    if (pid < 0) {
        // Error occurred
        fprintf(stderr, "Fork failed\n");
        return 0;
    } else if (pid == 0) {
        // Child process
        printf("Hello from the Child Process! (PID: %d, Parent PID: %d)\n", getpid(), getppid());
    } else {
        // Parent process
        wait(NULL);
        printf("Hello from the Parent Process! (PID: %d, Child PID: %d)\n", getpid(), pid);
    }

    return 0;
}
