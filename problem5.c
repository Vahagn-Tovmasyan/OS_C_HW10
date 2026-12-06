#include "common.h"
#define K 3
#define N 9
sem_t printers;
pthread_mutex_t mutex;
int active = 0, peak = 0;
void *job(void *arg) {
    int id = *(int *)arg;
    wait_sem(&printers);
    CHECK(pthread_mutex_lock(&mutex));
    active++;
    if (active > peak) peak = active;
    printf("Thread %d is printing (active: %d)\n", id, active);
    CHECK(pthread_mutex_unlock(&mutex));
    SYS(usleep(100000));
    CHECK(pthread_mutex_lock(&mutex));
    active--;
    printf("Thread %d finished (active: %d)\n", id, active);
    CHECK(pthread_mutex_unlock(&mutex));
    SYS(sem_post(&printers));
    return NULL;
}
int main(void) {
    pthread_t threads[N];
    int ids[N];
    SYS(sem_init(&printers, 0, K));
    CHECK(pthread_mutex_init(&mutex, NULL));
    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;
        CHECK(pthread_create(&threads[i], NULL, job, &ids[i]));
    }
    for (int i = 0; i < N; i++) CHECK(pthread_join(threads[i], NULL));
    printf("Printer limit: %d, Peak active: %d, Final active: %d\n", K, peak, active);
    SYS(sem_destroy(&printers));
    CHECK(pthread_mutex_destroy(&mutex));
    return peak <= K && active == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
