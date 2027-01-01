/*
 Combine PID and UTS namespaces
Now let's combine the concepts.

We will create a process that:
- Has an isolated hostname.
- Has an isolated PID namespace.
- Sees itself as PID 1.
- Runs a shell inside the isolated environment.
This is closer to a basic container.
*/

#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

int main(void)
{
    printf("Host PID: %d\n", getpid());

    // Create UTS and PID namespaces
    if (unshare(CLONE_NEWUTS | CLONE_NEWPID) == -1)
    {
        perror("unshare");
        return 1;
    }

    // Change hostname in new UTS namespace
    if (sethostname("my-container", 12) == -1)
    {
        perror("sethostname");
        return 1;
    }

    // Create child which enters new PID namespace
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        printf("\nInside isolated environment\n");

        printf("PID: %d\n", getpid());

        printf("Hostname: ");

        char hostname[256];

        if (gethostname(hostname, sizeof(hostname)) == -1)
        {
            perror("gethostname");
            _exit(1);
        }

        printf("%s\n", hostname);

        // Replace child process with shell
        execl("/bin/bash", "bash", "-i", NULL);

        perror("execl");
        _exit(1);
    }

    printf("\nHost sees container process PID: %d\n", pid);

    waitpid(pid, NULL, 0);

    printf("Container process exited.\n");

    return 0;
}

