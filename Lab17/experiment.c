#include "experiment.h"

#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define INCREMENTS 1000000L
#define MAX_THREADS 4

static long counter;

static void *
add_to_counter(void *arg)
{
    (void)arg;
    for (long i = 0; i < INCREMENTS; ++i)
        counter++;
    return NULL;
}

int
run_experiment(int thread_count)
{
    pthread_t threads[MAX_THREADS];
    int started = 0;
    int failed = 0;

    counter = 0;
    for (; started < thread_count; ++started) {
        int error = pthread_create(&threads[started], NULL, add_to_counter, NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            failed = 1;
            break;
        }
    }

    for (int i = 0; i < started; ++i) {
        int error = pthread_join(threads[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));
            failed = 1;
        }
    }

    if (failed)
        return 1;

    printf("threads = %d, counter = %ld (expected %ld)\n",
           thread_count, counter, thread_count * INCREMENTS);
    return 0;
}
