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
#include <pthread.h>
#include <semaphore.h>
using namespace std;

sem_t print_lock;      // the ONE semaphore, doing double duty:
                        //  - mutual exclusion around printing
                        //  - a spin-checked gate that also acts as the barrier
int iteration = 1;
int maxit;
bool done[3] = {false, false, false};

void *printLetter(void *arg)
{
    int id = *(int *)arg;          // 0 = p, 1 = q, 2 = r
    char letter = 'p'+id;
    int other1 = (id + 1) % 3;
    int other2 = (id + 2) % 3;

    while (true)
    {
        sem_wait(&print_lock);

        if (iteration > maxit)
        {
            sem_post(&print_lock);
            break;
        }

        if (done[other1] && done[other2])
        {
            // We're the last of the three to go this round: print,
            // then close out the round for everyone.
            for (int i = 0; i < iteration; i++) cout << letter;
            cout << endl;
            iteration++;
            done[0] = done[1] = done[2] = false;
        }
        else if (!done[id])
        {
            // Our turn hasn't happened yet this round: print and mark done.
            for (int i = 0; i < iteration; i++) cout << letter;
            done[id] = true;
        }
        // else: we've already printed this round, nothing to do —
        // just release the lock and spin again until the round resets.

        sem_post(&print_lock);
    }
    return nullptr;
}

int main()
{
    cout << "Enter number of iterations: ";
    if (!(cin >> maxit) || maxit <= 0)
    {
        cerr << "Please enter a positive integer.\n";
        return 1;
    }

    sem_init(&print_lock, 0, 1);

    pthread_t threads[3];
    int ids[3] = {0, 1, 2};
    for (int i = 0; i < 3; i++)
        pthread_create(&threads[i], nullptr, printLetter, &ids[i]);
    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], nullptr);

    sem_destroy(&print_lock);
    return 0;
}