#include "common.h"
#define BUFFER_SIZE 8
#define P 2
#define C 3
#define K 5
int buffer[BUFFER_SIZE];
int in_pos = 0, out_pos = 0;
int produced = 0, consumed = 0;
sem_t empty_slots, full_slots;
pthread_mutex_t buffer_mutex;
void *producer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < K; i++) {
        int item = id*K + i + 1;
        wait_sem(&empty_slots);
        CHECK(pthread_mutex_lock(&buffer_mutex));
        buffer[in_pos] = item;
        in_pos = (in_pos + 1) % BUFFER_SIZE;
        produced++;
        printf("Producer %d produced %d\n", id, item);
        CHECK(pthread_mutex_unlock(&buffer_mutex));
        SYS(sem_post(&full_slots));
    }
    return NULL;
}
void *consumer(void *arg) {
    int id = *(int *)arg;
    /* Distribute all items, including the remainder, among consumers. */
    int count = P*K/C + (id < P*K%C);
    for (int i = 0; i < count; i++) {
        wait_sem(&full_slots);
        CHECK(pthread_mutex_lock(&buffer_mutex));
        int item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;
        consumed++;
        printf("Consumer %d consumed %d\n", id, item);
        CHECK(pthread_mutex_unlock(&buffer_mutex));
        SYS(sem_post(&empty_slots));
    }
    return NULL;
}
int main(void) {
    pthread_t producers[P], consumers[C];
    int pids[P], cids[C];
    SYS(sem_init(&empty_slots, 0, BUFFER_SIZE));
    SYS(sem_init(&full_slots, 0, 0));
    CHECK(pthread_mutex_init(&buffer_mutex, NULL));
    for (int i = 0; i < C; i++) {
        cids[i] = i;
        CHECK(pthread_create(&consumers[i], NULL, consumer, &cids[i]));
    }
    for (int i = 0; i < P; i++) {
        pids[i] = i;
        CHECK(pthread_create(&producers[i], NULL, producer, &pids[i]));
    }
    for (int i = 0; i < P; i++) CHECK(pthread_join(producers[i], NULL));
    for (int i = 0; i < C; i++) CHECK(pthread_join(consumers[i], NULL));
    printf("Produced: %d, Consumed: %d\n", produced, consumed);
    SYS(sem_destroy(&empty_slots));
    SYS(sem_destroy(&full_slots));
    CHECK(pthread_mutex_destroy(&buffer_mutex));
    return produced == P*K && consumed == P*K ? EXIT_SUCCESS : EXIT_FAILURE;
}
