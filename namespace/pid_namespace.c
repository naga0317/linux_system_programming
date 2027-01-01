i
#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <errno.h>

int main(void)
{
    printf("Parent process PID: %d\n", getpid());

    // Create a new PID namespace
    if (unshare(CLONE_NEWPID) == -1)
    {
        perror("unshare");
        return 1;
    }

    printf("New PID namespace created.\n");

    // Create child process
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        // Child process
        printf("\nInside new PID namespace\n");

        printf("Child PID: %d\n", getpid());

        printf("Child PPID: %d\n", getppid());

        printf("Child is PID 1 in its namespace.\n");

        sleep(30);

        exit(0);
    }
    else
    {
        // Parent process
        printf("\nParent sees child PID: %d\n", pid);

        waitpid(pid, NULL, 0);

        printf("Child process exited.\n");
    }

    return 0;
}

