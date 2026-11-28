#include "mutex.h"

void pi_mutex_init(pi_mutex_t* m){

}

void pi_mutex_lock(pi_mutex_t* m){
    pthread_mutex_lock(&m->guard);
}

void pi_mutex_unlock(pi_mutex_t* m){
    pthread_mutex_unlock(&m->guard);
}
