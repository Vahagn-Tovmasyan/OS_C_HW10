#ifndef COMMON_H
#define COMMON_H
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
/* Fail fast on unrecoverable errors, including partial thread creation:
   exiting the process prevents other workers from waiting forever. */
static inline void check(int rc, const char *operation) {
    if (rc != 0) { fprintf(stderr, "%s: %s\n", operation, strerror(rc)); exit(EXIT_FAILURE); }
}
#define CHECK(call) check((call), #call)
#define SYS(call) do { if ((call) == -1) { perror(#call); exit(EXIT_FAILURE); } } while (0)
static inline void wait_sem(sem_t *s) {
    while (sem_wait(s) == -1) {
        if (errno == EINTR) continue;
        perror("sem_wait"); exit(EXIT_FAILURE);
    }
}
#endif
