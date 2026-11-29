#include "mutex.h"

void pi_mutex_init(pi_mutex_t* m){
    pthread_mutex_init(&(m->mutex), NULL);
    pthread_cond_init(&(m->cond), NULL);
    m->locked = 0;
}

void pi_mutex_lock(pi_mutex_t* m){
    pthread_mutex_lock(&(m->mutex));

    while(m->locked){
        pthread_cond_wait(&m->cond, &m->mutex);
    }

    m->locked = 1;
    m->owner = pthread_self();
    pthread_mutex_unlock(&m->mutex);
}

void pi_mutex_unlock(pi_mutex_t* m){
    pthread_mutex_lock(&(m->mutex));
    m->locked = 0;
    pthread_cond_signal(&m->cond);
    pthread_mutex_unlock(&m->mutex);
}
