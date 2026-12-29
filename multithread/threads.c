
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

void *thread_function(void *arg)
{
    int thread_id = *(int *)arg;

    printf("Thread %d is executing\n", thread_id);

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create multiple threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;

        int ret = pthread_create(
            &threads[i],
            NULL,
            thread_function,
            &thread_ids[i]
        );

        if (ret != 0)
        {
            fprintf(stderr, "Thread creation failed: %d\n", ret);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("All threads completed\n");

    return 0;
}

