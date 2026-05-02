#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Error: Exactly 2 arguments are required.\n");
        fprintf(stderr, "Usage: %s <argument>\n", argv[0]);
        return 1;
    }
    pid_t pid;
    pid = fork();

    if (pid < 0) {
        printf("fork failed");
    }
    else if (pid == 0) {
        printf("Hello from the Child Process! (PID: %d, Parent PID: %d)\n", getpid(), getppid());
        execlp(argv[1], argv[1], argv[2], NULL);
        perror("execlp");
        _exit(127);
    }
    else {
        int status;
        printf("Hello from the Parent Process! (PID: %d, Child PID: %d)\n", getpid(), pid);
        waitpid(pid, &status, 0);
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
            printf("%s completed successfully.\n", argv[1]);
        else if (WIFEXITED(status))
            printf("%s exited with status %d.\n", argv[1], WEXITSTATUS(status));
        else if (WIFSIGNALED(status))
            printf("%s killed by signal %d.\n", argv[1], WTERMSIG(status));
        printf("Exiting parent process\n");
    }
    return 0;
}