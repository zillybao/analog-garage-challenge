#include "mutex.h"
#include <pthread.h>
#include <stdio.h>

void* foo_l(void* arg){
    return NULL;
}

void* foo_m(void* arg){
    return NULL;
}

void* foo_h(void* arg){
    return NULL;
}

void create_with_prio(pthread_t* t, void* (*fn)(void*), void* arg, int prio){
    pthread_attr_t attr;
    struct sched_param sp;
    pthread_attr_init(&attr);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    sp.sched_priority = prio;
    pthread_attr_setschedparam(&attr, &sp);
    pthread_create(t, &attr, fn, arg);
    pthread_attr_destroy(&attr);
}

int main(){
    pthread_t thread1, thread2, thread3;

    pi_mutex_t m;
    pi_mutex_init(&m);

    thread_arg a1 = {&m, 1};
    thread_arg a2 = {&m, 2};
    thread_arg a3 = {&m, 3};
    
    create_with_prio(&thread1, foo_l, &a1, a1.prio);
    create_with_prio(&thread2, foo_m, &a2, a2.prio);
    create_with_prio(&thread3, foo_h, &a3, a3.prio);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    return 0;
}