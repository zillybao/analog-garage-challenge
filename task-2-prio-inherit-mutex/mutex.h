#include <pthread.h>

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    int locked;
    pthread_t owner;
    int owner_base_prio;
    int owner_eff_prio;
    int has_waiter;
    pthread_t waiter;
    int waiter_prio;
} pi_mutex_t;

typedef struct {
    pi_mutex_t* p;
    int prio;
} thread_arg;

void pi_mutex_init(pi_mutex_t* m);
void pi_mutex_lock(pi_mutex_t* m, int prio);
void pi_mutex_unlock(pi_mutex_t* m);