#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int data_available = 0;

void *producer(void *arg)
{
    sleep(3);

    data_available = 1;

    printf("Producer: Data produced\n");

    return NULL;
}

void *consumer(void *arg)
{
    while (data_available == 0)
    {
        // Busy waiting
    }

    printf("Consumer: Data consumed\n");

    return NULL;
}

int main()
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, producer, NULL);
    pthread_create(&t2, NULL, consumer, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
