#include <pthread.h>

typedef struct {
    pthread_mutex_t guard;
    pthread_cond_t cv;
    int locked;
    pthread_t owner;
} pi_mutex_t;

void pi_mutex_init(pi_mutex_t* m);
void pi_mutex_lock(pi_mutex_t* m);
void pi_mutex_unlock(pi_mutex_t* m);