#include <stdio.h>
#include <pthread.h>

void *one(void *arg)
{
    for(int i = 1; i <= 5; i++)
    {
        printf("Thread 1: %d\n", i);
    }
    return NULL;
}

void *two(void *arg)
{
    for(int i = 6; i <= 10; i++)
    {
        printf("Thread 2: %d\n", i);
    }
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, one, NULL);
    pthread_create(&t2, NULL, two, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
