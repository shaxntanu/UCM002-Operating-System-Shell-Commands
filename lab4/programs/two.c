#include <stdio.h>
#include <pthread.h>

void *work1(void *arg)
{
    printf("Worker 1\n");
    return NULL;
}

void *work2(void *arg)
{
    printf("Worker 2\n");
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, work1, NULL);
    pthread_create(&t2, NULL, work2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
