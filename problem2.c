#include "common.h"
#define N 4
#define M 1000
long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;
int use_spin, long_cs;
void *worker(void *arg) {
    int delta = *(int *)arg;
    for (int i = 0; i < M; i++) {
        if (use_spin) CHECK(pthread_spin_lock(&spin));
        else CHECK(pthread_mutex_lock(&mutex));
        if (delta == 1) balance++;
        else balance--;
        if (long_cs) SYS(usleep(100));
        if (use_spin) CHECK(pthread_spin_unlock(&spin));
        else CHECK(pthread_mutex_unlock(&mutex));
    }
    return NULL;
}
int main(int argc, char **argv) {
    if (argc != 3 || (strcmp(argv[1], "mutex") && strcmp(argv[1], "spin")) ||
        (strcmp(argv[2], "short") && strcmp(argv[2], "long"))) {
        fprintf(stderr, "Usage: %s mutex|spin short|long\n", argv[0]); return EXIT_FAILURE;
    }
    use_spin = !strcmp(argv[1], "spin");
    long_cs = !strcmp(argv[2], "long");
    if (use_spin) CHECK(pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE));
    else CHECK(pthread_mutex_init(&mutex, NULL));
    pthread_t threads[N];
    int delta[N] = {1, 1, -1, -1};
    for (int i = 0; i < N; i++) CHECK(pthread_create(&threads[i], NULL, worker, &delta[i]));
    for (int i = 0; i < N; i++) CHECK(pthread_join(threads[i], NULL));
    printf("Mode: %s + %s\nFinal balance: %lld\n", argv[1], argv[2], balance);
    if (use_spin) CHECK(pthread_spin_destroy(&spin));
    else CHECK(pthread_mutex_destroy(&mutex));
    return balance == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
