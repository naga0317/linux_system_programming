/*
 pid_uts.c previous program created a PID namespace, but ps uses /proc to display process information.

If /proc is still mounted from the host's mount namespace, the process listing won't correctly represent the isolated PID namespace.

To fix this, we also create a mount namespace and mount a fresh proc filesystem.
*/   


#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <sys/mount.h>
#include <errno.h>

int main(void)
{
    printf("Host PID before isolation: %d\n", getpid());

    // Create new UTS, PID and mount namespaces
    if (unshare(CLONE_NEWUTS |
                CLONE_NEWPID |
                CLONE_NEWNS) == -1)
    {
        perror("unshare");
        return 1;
    }

    // Change hostname
    if (sethostname("my-container", 12) == -1)
    {
        perror("sethostname");
        return 1;
    }

    // Create child to enter PID namespace
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        // Make mount propagation private
        if (mount(NULL, "/", NULL,
                  MS_REC | MS_PRIVATE, NULL) == -1)
        {
            perror("mount private");
            _exit(1);
        }

        // Mount a new proc filesystem
        if (mount("proc", "/proc", "proc", 0, NULL) == -1)
        {
            perror("mount proc");
            _exit(1);
        }

        printf("\nInside container:\n");

        printf("PID: %d\n", getpid());

        printf("Hostname: ");

        char hostname[256];

        if (gethostname(hostname, sizeof(hostname)) == -1)
        {
            perror("gethostname");
            _exit(1);
        }

        printf("%s\n", hostname);

        printf("\nStarting isolated shell...\n");

        execl("/bin/bash", "bash",
              "--noprofile", "--norc", "-i", NULL);

        perror("execl");
        _exit(1);
    }

    printf("Host sees child PID: %d\n", pid);

    waitpid(pid, NULL, 0);

    printf("Container exited.\n");

    return 0;
}

