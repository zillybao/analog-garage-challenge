#include "mutex.h"
#include <pthread.h>
#include <stdio.h>

void busy(int iters){
    volatile int sink = 0;
    for (int i = 0 - iters; i < iters; i++){
        sink += i;
    }
}

void* foo_l(void* arg){
    thread_arg* a = arg;
    printf("low prio thread req\n");
    pi_mutex_lock(a->p, a->prio);
    printf("low prio thread start\n");
    busy(10000000);
    printf("low prio thread done\n");
    pi_mutex_unlock(a->p);
    return NULL;
}

void* foo_m(void* arg){
    busy(2500000);
    printf("med prio thread start\n");
    busy(10000000);
    printf("med prio thread end\n");
    return NULL;
}

void* foo_h(void* arg){
    thread_arg* a = arg;
    busy(5000000);
    printf("high prio thread req\n");
    pi_mutex_lock(a->p, a->prio);
    printf("high prio thread start\n");
    busy(10000000);
    printf("high prio thread end\n");
    pi_mutex_unlock(a->p);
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

    // min is -15 max is 15 for me
    thread_arg a1 = {&m, 0};
    thread_arg a2 = {&m, 5};
    thread_arg a3 = {&m, 10};
    
    create_with_prio(&thread1, foo_l, &a1, a1.prio);
    create_with_prio(&thread2, foo_m, &a2, a2.prio);
    create_with_prio(&thread3, foo_h, &a3, a3.prio);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    // printf("min=%d max=%d\n",
    //     sched_get_priority_min(SCHED_FIFO),
    //     sched_get_priority_max(SCHED_FIFO));

    return 0;
}