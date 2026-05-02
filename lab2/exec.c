#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // execl("/bin/ls", "ls", "-l", NULL);
    // execlp("ls", "ls", "-l", NULL);
    char *args[] = {"ls", "-l", NULL};
    execvp("ls", args);
    printf("Exec not successful");
    return 0;
}