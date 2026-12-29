
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX 20

sem_t odd_sem;
sem_t even_sem;

void *print_odd(void *arg)
{
    for (int i = 1; i <= MAX; i += 2)
    {
        sem_wait(&odd_sem);

        printf("Thread 1: %d\n", i);

        sem_post(&even_sem);
    }

    return NULL;
}

void *print_even(void *arg)
{
    for (int i = 2; i <= MAX; i += 2)
    {
        sem_wait(&even_sem);

        printf("Thread 2: %d\n", i);

        sem_post(&odd_sem);
    }

    return NULL;
}

int main()
{
    pthread_t t1, t2;

    // Initialize semaphores
    sem_init(&odd_sem, 0, 1);
    sem_init(&even_sem, 0, 0);

    // Create threads
    pthread_create(&t1, NULL, print_odd, NULL);
    pthread_create(&t2, NULL, print_even, NULL);

    // Wait for threads
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Destroy semaphores
    sem_destroy(&odd_sem);
    sem_destroy(&even_sem);

    return 0;
}

