#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid;
    int status;

    printf("[PARENT] PID=%d  TID=%d\n", getpid(), gettid());

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        printf("[CHILD]  PID=%d  TID=%d  PPID=%d\n", getpid(), gettid(), getppid());
        printf("[CHILD]  Running execl(\"ls\") ...\n");

        execl("/bin/ls", "ls", "-l", NULL);

        perror("execl failed");
        exit(1);
    }

    printf("[PARENT] Forked child PID=%d, waiting...\n", pid);
    waitpid(pid, &status, 0);
    printf("[PARENT] Child exited with status %d\n", WEXITSTATUS(status));

    return 0;
}
