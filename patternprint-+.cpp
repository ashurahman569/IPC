// Run two threads.
// a. Thread1 prints _
// b. Thread 2 prints +
// Take an input N from the user. Now, these two threads should run in a way that the following
// pattern is printed on the console.
// _________+
// ________++
// _______+++
// ______++++
// _____+++++
// Here, N = 10. The first line prints 9 _ and 1 +. 
// The last line prints 5 _ and 5 +.

#include <iostream>
#include <fstream>
#include <pthread.h>
#include <semaphore.h>
#include <queue>
#include <unistd.h>
#include <chrono>
#include <atomic>
#include <random>
using namespace std;

int N;
int n1;
int n2;
int halfmark;
sem_t turn1;
sem_t turn2;

void * print1 (void * arg){
    while(1){
        sem_wait(&turn1);
        if (n1< halfmark) {
            sem_post(&turn2);
            break;
        }
        for(int i=0;i<n1;i++) cout<< "_";
        n1--;
        sem_post(&turn2);
    }
    return nullptr;
}

void * print2 (void * arg){
    while(1){
        sem_wait(&turn2);
        if (n2> halfmark) {
            sem_post(&turn1);
            break;
        }
        for(int i=0;i<n2;i++) cout<< "+";
        cout<<endl;
        n2++;
        sem_post(&turn1);
    }
    return nullptr;
}

int main(){
    cout<< "Enter N: ";
    cin>> N;
    n1 = N-1;
    n2 = 1;
    halfmark = N/2;
    sem_init(&turn1,0,1); //pingpong
    sem_init(&turn2,0,0);
    pthread_t thread1, thread2;
    pthread_create(&thread1,nullptr,print1,nullptr);
    pthread_create(&thread2,nullptr,print2,nullptr);
    pthread_join(thread1,nullptr);
    pthread_join(thread2,nullptr);
}