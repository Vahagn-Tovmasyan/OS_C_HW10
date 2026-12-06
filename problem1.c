#include "common.h"
#define N 4
#define M 1000000
long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;
enum { NONE, MUTEX, SPIN } mode;
void *worker(void *arg) {
    (void)arg;
    for (int i = 0; i < M; i++) {
        if (mode == MUTEX) CHECK(pthread_mutex_lock(&mutex));
        else if (mode == SPIN) CHECK(pthread_spin_lock(&spin));
        counter++;
        if (mode == MUTEX) CHECK(pthread_mutex_unlock(&mutex));
        else if (mode == SPIN) CHECK(pthread_spin_unlock(&spin));
    }
    return NULL;
}
int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "Usage: %s none|mutex|spin\n", argv[0]); return EXIT_FAILURE; }
    if (!strcmp(argv[1], "none")) mode = NONE;
    else if (!strcmp(argv[1], "mutex")) mode = MUTEX;
    else if (!strcmp(argv[1], "spin")) mode = SPIN;
    else { fprintf(stderr, "Invalid mode\n"); return EXIT_FAILURE; }
    if (mode == MUTEX) CHECK(pthread_mutex_init(&mutex, NULL));
    if (mode == SPIN) CHECK(pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE));
    pthread_t threads[N];
    for (int i = 0; i < N; i++) CHECK(pthread_create(&threads[i], NULL, worker, NULL));
    for (int i = 0; i < N; i++) CHECK(pthread_join(threads[i], NULL));
    printf("Mode: %s\nExpected: %lld\nActual:   %lld\n", argv[1], (long long)N*M, counter);
    if (mode == MUTEX) CHECK(pthread_mutex_destroy(&mutex));
    if (mode == SPIN) CHECK(pthread_spin_destroy(&spin));
    return mode != NONE && counter != (long long)N*M ? EXIT_FAILURE : EXIT_SUCCESS;
}
