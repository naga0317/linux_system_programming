
#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/utsname.h>

int main(void)
{
    struct utsname uts;

    printf("Before creating namespace:\n");

    if (uname(&uts) == -1)
    {
        perror("uname");
        return 1;
    }

    printf("Hostname: %s\n", uts.nodename);

    // Create a new UTS namespace
    if (unshare(CLONE_NEWUTS) == -1)
    {
        perror("unshare");
        return 1;
    }

    printf("\nAfter creating UTS namespace:\n");

    // Change hostname inside new namespace
    if (sethostname("my-container", 12) == -1)
    {
        perror("sethostname");
        return 1;
    }

    if (uname(&uts) == -1)
    {
        perror("uname");
        return 1;
    }

    printf("Hostname: %s\n", uts.nodename);

    printf("\nProcess PID: %d\n", getpid());

    return 0;
}

