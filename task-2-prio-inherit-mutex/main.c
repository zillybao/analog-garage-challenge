#include "mutex.h"
#include <pthread.h>
#include <stdio.h>

int x = 0;

void* foo(void* arg){
    pi_mutex_t* mutex = arg;
    for (int i = 0; i < 1000000; i++){
        pi_mutex_lock(mutex);
        x = x + 1;
        pi_mutex_unlock(mutex);
    }
    return NULL;
}

// void* foo_a(void* arg){
//     mut_t* mut = arg;

//     printf("thread a start: wait until ready\n");
//     pthread_mutex_lock(&mut->mutex);

//     while (!ready) {
//         pthread_cond_wait(&mut->cond, &mut->mutex);
//     }

//     printf("thread a got it\n");
//     pthread_mutex_unlock(&mut->mutex);
//     return NULL;
// }

// void* foo_b(void* arg){
//     mut_t* mut = arg;
    
//     printf("thread b starting: wait\n");
//     Sleep(3000);

//     pthread_mutex_lock(&mut->mutex);
//     ready = 1;
//     pthread_cond_signal(&mut->cond);
//     pthread_mutex_unlock(&mut->mutex);
//     return NULL;
// }

int main(){
    pthread_t thread1, thread2;

    pi_mutex_t m;
    pi_mutex_init(&m);
    
    pthread_create(&thread1, NULL, foo, &m);
    pthread_create(&thread2, NULL, foo, &m);

    // pthread_create(&thread1, NULL, foo_a, &m);
    // pthread_create(&thread2, NULL, foo_b, &m);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("x: %d\n", x);
    return 0;
}