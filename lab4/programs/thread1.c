#include <stdio.h>
#include <pthread.h>

void *work(void *arg)
{
    printf("I am a thread\n");
    return NULL;
}

int main()
{
    pthread_t t;
    pthread_create(&t, NULL, work, NULL);
    pthread_join(t, NULL);
    return 0;
}
