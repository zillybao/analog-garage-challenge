#include "mutex.h"

void pi_mutex_init(pi_mutex_t* m){
    pthread_mutex_init(&(m->mutex), NULL);
    pthread_cond_init(&(m->cond), NULL);
    m->has_waiter = 0;
    m->locked = 0;
}

void pi_mutex_lock(pi_mutex_t* m, int prio){
    pthread_mutex_lock(&(m->mutex));
    while(m->locked){
        m->has_waiter = 1;
        m->waiter = pthread_self();
        if (m->owner_eff_prio < prio){
            struct sched_param sp;
            sp.sched_priority = prio;
            pthread_setschedparam(m->owner, SCHED_FIFO, &sp);
            m->owner_eff_prio = sp.sched_priority;
        }
        pthread_cond_wait(&m->cond, &m->mutex);
    }
    m->has_waiter = 0;
    m->locked = 1;
    m->owner = pthread_self();
    m->owner_base_prio = prio;
    m->owner_eff_prio = prio;
    pthread_mutex_unlock(&m->mutex);
}

void pi_mutex_unlock(pi_mutex_t* m){
    pthread_mutex_lock(&(m->mutex));
    struct sched_param sp;
    sp.sched_priority = m->owner_base_prio;
    pthread_setschedparam(m->owner, SCHED_FIFO, &sp);
    m->locked = 0;
    m->has_waiter = 0;
    pthread_cond_signal(&m->cond);
    pthread_mutex_unlock(&m->mutex);
}
