#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>

extern char **environ;

int main(void)
{
    pid_t pid;
    int status;
    char *argv[] = { "echo", "Hello from posix_spawn!", NULL };

    printf("[PARENT] PID=%d  TID=%d\n", getpid(), gettid());
    printf("[PARENT] Calling posix_spawn() with echo...\n");

    int ret = posix_spawn(&pid, "/bin/echo", NULL, NULL, argv, environ);

    if (ret != 0) {
        perror("posix_spawn failed");
        return 1;
    }

    printf("[PARENT] Spawned child PID=%d  (my TID=%d)\n", pid, gettid());

    waitpid(pid, &status, 0);

    printf("[PARENT] Child PID=%d exited with status %d\n", pid, WEXITSTATUS(status));

    return 0;
}
