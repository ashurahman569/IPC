#include <iostream>
#include <fstream>
#include <pthread.h>
#include <semaphore.h>
#include <queue>
#include <unistd.h>
#include <chrono>
#include <atomic>
using namespace std;
sem_t print;
int N;
int iteration = 1;
int count = 0; //3 for A, 5 for B, 7 for C
void * printA (void * arg){
    while(1){
        sem_wait(&print);
        if (iteration > N) {
            sem_post(&print);
            break;
        }
        cout<< "A";
        if (count != 3 && count != 8 && count != 10) {
            count+= 3;
        }
        if (count == 15){
            cout<<endl;
            iteration++;
            count = 0;
        }
        sem_post(&print);
    }
    return nullptr;
}

void * printB (void * arg){
    while(1){
        sem_wait(&print);
        if (iteration > N) {
            sem_post(&print);
            break;
        }
        cout<< "B";
        if (count != 5 && count != 8 && count != 12) {
            count+= 5;
        }
        if (count == 15){
            cout<<endl;
            iteration++;
            count = 0;
        }
        sem_post(&print);
    }
    return nullptr;
}

void * printC (void * arg){
    while(1){
        sem_wait(&print);
        if (iteration > N) {
            sem_post(&print);
            break;
        }
        cout<< "C";
        if (count != 7 && count != 10 && count != 12) {
            count+= 7;
        }
        if (count == 15){
            cout<<endl;
            iteration++;
            count = 0;
        }
        sem_post(&print);
    }
    return nullptr;
}

int main(){
    scanf("%d", &N);
    sem_init(&print,0,1);
    pthread_t threadA, threadB, threadC;
    pthread_create(&threadA,nullptr,printA,nullptr);
    pthread_create(&threadB,nullptr,printB,nullptr);
    pthread_create(&threadC,nullptr,printC,nullptr);
    pthread_join(threadA,nullptr);
    pthread_join(threadB,nullptr);
    pthread_join(threadC,nullptr);
    return 0;
}