// Run three threads.
// a. Thread1 prints A in an infinite loop
// b. Thread2 prints B in an infinite loop
// c. Thread3 prints C in an infinite loop
// Now, these three threads should run independently. At each iteration, L letters are printed in a
// line followed by a $. There are N iterations.
// Input format: <iteration count> <number of letters per line>
// Input: 3 10
// Output:
// ABCBCBCBAC$ [iteration 1]
// CBAABCACBB$ [iteration 2]
// BACBCABABA$ [iteration 3]
// Note that the letters can appear in any sequence.
// Implement this using one semaphore only.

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

int get_random_number(double lambda) {
  random_device rd;
  mt19937 generator(rd());
  poisson_distribution<int> poissonDist(lambda);
  return poissonDist(generator);
}

sem_t print;
int N;
int L;
int iteration = 1;
int count = 0;
void * printA (void * arg){
    while(1){
    sleep(get_random_number(2)+1);
    sem_wait(&print);
    if(iteration > N) {
        sem_post(&print);
        break;
    }
    cout<< "A";
    count++;
    if(count == L){
        count = 0;
        iteration++;
        cout<<"$"<<endl;
    }
    sem_post(&print);
    }
    return nullptr;
}

void * printB (void * arg){
    while(1){
    sleep(get_random_number(2)+1);
    sem_wait(&print);
    if(iteration > N) {
        sem_post(&print);
        break;
    }
    cout<< "B";
    count++;
    if(count == L){
        count = 0;
        iteration++;
        cout<<"$"<<endl;
    }
    sem_post(&print);
    }
    return nullptr;
}
void * printC (void * arg){
    while(1){
    sleep(get_random_number(2)+1);
    sem_wait(&print);
    if(iteration > N) {
        sem_post(&print);
        break;
    }
    cout<< "C";
    count++;
    if(count == L){
        count = 0;
        iteration++;
        cout<<"$"<<endl;
    }
    sem_post(&print);
    }
    return nullptr;
}

int main(){
    scanf("%d %d", &N, &L);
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