//  #include "mutex.h"
#include <pthread.h>
#include <stdio.h>

int x = 0;

void* foo(void* arg){
    pthread_mutex_t* mutex = arg;
    for (int i = 0; i < 1000000; i++){
        pthread_mutex_lock(mutex);
        x = x + 1;
        pthread_mutex_unlock(mutex);
    }
    return NULL;
}

int main(){
    pthread_t thread1, thread2;
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex, NULL);
    pthread_create(&thread1, NULL, foo, &mutex);
    pthread_create(&thread2, NULL, foo, &mutex);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    printf("x: %d\n", x);
    return 0;
}