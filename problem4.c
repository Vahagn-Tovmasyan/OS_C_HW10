#include "common.h"
#define N 5
sem_t semA, semB, semC;
void *thread_A(void *arg) {
    (void)arg;
    for (int i = 0; i < N; i++) {
        wait_sem(&semA); printf("A %d\n", i); SYS(sem_post(&semB));
    }
    return NULL;
}
void *thread_B(void *arg) {
    (void)arg;
    for (int i = 0; i < N; i++) {
        wait_sem(&semB); printf("B %d\n", i); SYS(sem_post(&semC));
    }
    return NULL;
}
void *thread_C(void *arg) {
    (void)arg;
    for (int i = 0; i < N; i++) {
        wait_sem(&semC); printf("C %d\n", i); SYS(sem_post(&semA));
    }
    return NULL;
}
int main(void) {
    pthread_t a, b, c;
    SYS(sem_init(&semA, 0, 1));
    SYS(sem_init(&semB, 0, 0));
    SYS(sem_init(&semC, 0, 0));
    CHECK(pthread_create(&a, NULL, thread_A, NULL));
    CHECK(pthread_create(&b, NULL, thread_B, NULL));
    CHECK(pthread_create(&c, NULL, thread_C, NULL));
    CHECK(pthread_join(a, NULL));
    CHECK(pthread_join(b, NULL));
    CHECK(pthread_join(c, NULL));
    SYS(sem_destroy(&semA));
    SYS(sem_destroy(&semB));
    SYS(sem_destroy(&semC));
    return EXIT_SUCCESS;
}
