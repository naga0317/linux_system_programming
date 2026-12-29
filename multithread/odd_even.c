
#include <stdio.h>
#include <pthread.h>

#define MAX 20

int counter = 1;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *print_odd(void *arg)
{
    while (1)
    {
        pthread_mutex_lock(&mutex);

        while (counter <= MAX && counter % 2 == 0)
        {
            pthread_cond_wait(&cond, &mutex);
        }

        if (counter > MAX)
        {
            pthread_cond_broadcast(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        printf("Thread 1: %d\n", counter);
        counter++;

        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void *print_even(void *arg)
{
    while (1)
    {
        pthread_mutex_lock(&mutex);

        while (counter <= MAX && counter % 2 != 0)
        {
            pthread_cond_wait(&cond, &mutex);
        }

        if (counter > MAX)
        {
            pthread_cond_broadcast(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        printf("Thread 2: %d\n", counter);
        counter++;

        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main()
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, print_odd, NULL);
    pthread_create(&t2, NULL, print_even, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}

