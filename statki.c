#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

static pthread_mutex_t tugs_mtx=PTHREAD_MUTEX_INITIALIZER;
//static pthread_mutex_t tugs_give_mtx=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cnd_available_tugs=PTHREAD_COND_INITIALIZER;
                        
static pthread_mutex_t place_mtx=PTHREAD_MUTEX_INITIALIZER;
//static pthread_mutex_t place_get_mtx=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cnd_available_place=PTHREAD_COND_INITIALIZER;

__thread int tugs_needed;
static int available_place=2; 
static int available_tugs=4;

void get_tugs(int id){ 
    printf("chce holowniki%d\n", id);
    pthread_mutex_lock(&tugs_mtx);
 
    while(available_tugs<tugs_needed){
        
        //printf("czekam na holowniki %d\n",&id);
        pthread_cond_wait(&cnd_available_tugs, &tugs_mtx); 
        
    }
    available_tugs-=tugs_needed;
 
    pthread_mutex_unlock(&tugs_mtx);
}
void give_tugs(int id){
  pthread_mutex_lock(&tugs_mtx);
  
  available_tugs+=tugs_needed;
  printf("zwalniam holowniki %d \n", id);
  pthread_cond_broadcast(&cnd_available_tugs);
  
  pthread_mutex_unlock(&tugs_mtx);
}
void get_place(int id){
    printf("chce miejsce %d\n", id);
    pthread_mutex_lock(&place_mtx);
 
    while(available_place<=0){
      // printf("czekam na miejsce");
        pthread_cond_wait(&cnd_available_place,&place_mtx); 
    }
    --available_place;
 
    pthread_mutex_unlock(&place_mtx);
}
void give_place(int id){ 
  pthread_mutex_lock(&place_mtx);
  
  ++available_place;
  printf("zwalniam miejsce %d \n", id);
  pthread_cond_broadcast(&cnd_available_place);
  
  pthread_mutex_unlock(&place_mtx);
}

void *ship1(void *arg){
    tugs_needed=2;
    get_tugs(1);
    give_tugs(1);
    get_place(1);
    int time = rand()%10;
    sleep(time);
    give_place(1);
    get_tugs(1);
    give_tugs(1);
    return NULL;
}
void *ship2(void *arg){
    tugs_needed=3;
    get_tugs(2);
    get_place(2);
    give_tugs(2);
    int time = rand()%10;
    sleep(time);
    get_tugs(2);
    give_place(2);
    give_tugs(2);
    return NULL;
}
void *ship3(void *arg){
    printf("chce holowniki\n");
    tugs_needed=4;
    get_tugs(3);
    get_place(3);
    give_tugs(3);
    int time = rand()%10;
    sleep(time);
    get_tugs(3);
    give_place(3);
    give_tugs(3);
    return NULL;
}
    
int main(){
srand(time(NULL)); 
pthread_t w1,w2,w3;
pthread_create(&w1,NULL,ship1,NULL);
pthread_create(&w2,NULL,ship2,NULL);
pthread_create(&w3,NULL,ship3,NULL);

pthread_join(w1,NULL);
pthread_join(w2,NULL);
pthread_join(w3,NULL);
}