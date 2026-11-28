#include <stdio.h>
#include <pthread.h>

#define N   4
pthread_mutex_t locks[N] = {PTHREAD_MUTEX_INITIALIZER};

void *Nth_process(void *number)
{   
    int i = *(int*) number;
    pthread_mutex_lock(&locks[i % N]);
    printf("Process %d: starting...\n", (i % N) + 1);

    sleep(1);
    
    printf("Process %d: attempt to work with value %d...\n", (i % N) + 1, ((i + 1) % N) + 1);
    pthread_mutex_lock(&locks[(i + 1) % N]);

    printf("Process %d: value %d aquired!\n", (i % N) + 1, ((i + 1) % N) + 1);
    pthread_mutex_unlock(&locks[(i + 1) % N]);

    printf("Process %d: exiting...\n", (i % N) + 1);
    pthread_mutex_unlock(&locks[i % N]);
}

int main(void)
{
    pthread_t threads[N];

    for (int i = 0; i < N; ++i)
        if (pthread_create(&threads[i], NULL, Nth_process, (void *)&i)) {
            puts("Error: pthread_create failed!");
            return 1;
        }

    for (int i = 0; i < N; ++i)
        pthread_join(threads[i], NULL);
    
    return 0;
}