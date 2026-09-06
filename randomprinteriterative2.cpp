// Run three threads.
// a. Thread1 prints p in an infinite loop
// b. Thread2 prints q in an infinite loop
// c. Thread3 prints r in an infinite loop
// Now, these three threads should run in a way that at each iteration, p, q and r all three are
// printed before moving on to the next iteration and the number of each letter to be printed at
// each iteration increases with the iteration count . So, the output may look like. *

// pqr [iteration 1]
// qqpprr [iteration 2]
// pppqqqrrr [iteration 3]

// ....

// Implement this using semaphore only. Take iteration count as input.
// Hint: Only one semaphore lock will suffice for this code.
// Create a file <student_id>.cpp and submit it.
// *If you can generate the following output correctly, you will get 8/10. If you can implement it with
// randomness, you will get 10 points.

// pqr [iteration 1]
// ppqqrr [iteration 2]
// pppqqqrrr [iteration 3]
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
int iteration = 1;
int count = 0; //p=3,q=5,r=7
int maxit;

void *printp(void *arg)
{
    while (true)
    {
        sleep(1);
        sem_wait(&print);

        if (iteration > maxit) {
            sem_post(&print);
            break;
        }

        if (count != 3 && count != 8 && count != 10)
        {
            for (int i = 0; i < iteration; i++)
            {
            cout << "p";
            }
            count += 3;
            if (count == 15){
                count = 0;
                cout<<endl;
                iteration++;
            }
        }
        sem_post(&print);
    }
    return nullptr;
}

void *printq(void *arg)
{
    while (true)
    {
        sleep(1);
        sem_wait(&print);

        if (iteration > maxit) {
            sem_post(&print);
            break;
        }

        if (count != 5 && count != 8 && count != 12)
        {
            for (int i = 0; i < iteration; i++)
            {
            cout << "q";
            }
            count += 5;
            if (count == 15){
                count = 0;
                cout<<endl;
                iteration++;
            }
        }
        sem_post(&print);
    }
    return nullptr;
}

void *printr(void *arg)
{
    while (true)
    {
        sleep(1);
        sem_wait(&print);

        if (iteration > maxit) {
            sem_post(&print);
            break;
        }

        if (count != 7 && count != 10 && count != 12)
        {
            for (int i = 0; i < iteration; i++)
            {
            cout << "r";
            }
            count += 7;
            if (count == 15){
                count = 0;
                cout<<endl;
                iteration++;
            }
        }
        sem_post(&print);
    }
    return nullptr;
}

int main()
{
    cout << "Enter number of iterations: ";
    cin >> maxit;

    sem_init(&print, 0, 1);
    pthread_t p, q, r;
    pthread_create(&p, nullptr, printp, nullptr);
    pthread_create(&q, nullptr, printq, nullptr);
    pthread_create(&r, nullptr, printr, nullptr);
    pthread_join(p, nullptr);
    pthread_join(q, nullptr);
    pthread_join(r, nullptr);
}