#include<iostream>
#include<fstream>
#include<pthread.h>
#include<semaphore.h>
#include<queue>
#include<unistd.h>
#include<chrono>
#include<atomic>
using namespace std;
using namespace chrono;
#include <random>

int get_random_number(double lambda) {
  random_device rd;
  mt19937 generator(rd());
  poisson_distribution<int> poissonDist(lambda);
  return poissonDist(generator);
}

FILE* in;
ofstream out;
pthread_mutex_t out_lock;

pthread_mutex_t* lock; // station locks
sem_t* group; // group semaphores                     
pthread_mutex_t* groupCountLock;

int* groupCount;

sem_t rw_mutex;
pthread_mutex_t read_count_mutex;
int read_count = 0;
int completed_operations = 0;
atomic<bool> simulation_done(false);

int N,M,x,y,c;
steady_clock::time_point start_time; 

int elapsedTime(){
    return (int)duration_cast<seconds>(steady_clock::now() - start_time).count();
}

void log(const string &msg){
    pthread_mutex_lock(&out_lock);
    out << msg << endl;
    out.flush();
    pthread_mutex_unlock(&out_lock);
}

void initStationLock(int n){
    lock = new pthread_mutex_t[n];
    for(int i=0;i<n;i++)
    {
        pthread_mutex_init(&lock[i],0);
    }
}

void initGroupLock(int c, int M){
    group = new sem_t[c];
    groupCountLock = new pthread_mutex_t[c];
    groupCount = new int[c];
    for(int i=0;i<c;i++) {
        sem_init(&group[i],0,0);
        pthread_mutex_init(&groupCountLock[i],0);
        groupCount[i] = 0;
    }
}

void * recreate (void * arg){
    int id = *((int*)arg);

    int n = get_random_number(4)+1;
    sleep(n);
    log("Operative " + to_string(id) + " has arrived at typewriting station at time " + to_string(elapsedTime()));

    int station = id % 4 + 1;
    int groupnum = (id-1)/M + 1;

    pthread_mutex_lock(&lock[station-1]);
    sleep(x);
    log("Operative " + to_string(id) + " has completed document recreation at time " + to_string(elapsedTime()));
    pthread_mutex_unlock(&lock[station-1]);

    pthread_mutex_lock(&groupCountLock[groupnum-1]);
    groupCount[groupnum-1]++;
    bool done = (groupCount[groupnum-1] == M);
    pthread_mutex_unlock(&groupCountLock[groupnum-1]);

    if (done) sem_post(&group[groupnum-1]);

    if (id % M == 0) { // leader
        sem_wait(&group[groupnum-1]);   // wait until done
        log("Unit " + to_string(groupnum) + " has completed document recreation phase at time " + to_string(elapsedTime()));

        sem_wait(&rw_mutex);
        sleep(y);
        completed_operations++;
        log("Unit " + to_string(groupnum) + " has completed intelligence distribution at time " + to_string(elapsedTime()));
        sem_post(&rw_mutex);
    }
    return nullptr;
}

void * staffReader(void * arg){
    int staffId = *((int*)arg);
    while(!simulation_done.load()){
        sleep(get_random_number(3)+4);
        pthread_mutex_lock(&read_count_mutex);
        read_count++;
        if (read_count == 1) sem_wait(&rw_mutex);
        pthread_mutex_unlock(&read_count_mutex);

        log("Intelligence Staff "+to_string(staffId)+" began reviewing logbook at time "+to_string(elapsedTime())+". Operations completed = "+to_string(completed_operations));
        sleep(1);

        pthread_mutex_lock(&read_count_mutex);
        read_count--;
        if (read_count == 0) sem_post(&rw_mutex);
        pthread_mutex_unlock(&read_count_mutex);

        if (simulation_done.load()) break;
    }
    return nullptr;
}

int main(){	
    in = fopen("input.txt", "r");
    fscanf(in, "%d %d", &N, &M);  // N = number of operatives, M = operatives per group
    fscanf(in, "%d %d", &x, &y);
    fclose(in);
    c = N/M;

    out.open("output.txt");
    pthread_mutex_init(&out_lock,0);

    initStationLock(4);
    initGroupLock(c, M);

    sem_init(&rw_mutex,0,1);
    pthread_mutex_init(&read_count_mutex,0);
    start_time = steady_clock::now();

    pthread_t staffThreads[2];
    int staffIds[2] = {1,2};
    pthread_create(&staffThreads[0],NULL,staffReader,&staffIds[0]);
    pthread_create(&staffThreads[1],NULL,staffReader,&staffIds[1]);

    pthread_t* threads = new pthread_t[N];
    int* ids = new int[N];
    for (int i=0;i<c;i++) {
        for(int j=0;j<M;j++) {
            int idx = i*M+j;
            ids[idx] = idx+1;
            pthread_create(&threads[idx],NULL,recreate,(void*)&ids[idx]);
        }
    }

    for (int i=0;i<N;i++) {
        pthread_join(threads[i],NULL);
    }

    simulation_done.store(true);
    pthread_join(staffThreads[0],NULL);
    pthread_join(staffThreads[1],NULL);

    delete[] threads;
    delete[] ids;
    out.close();
    sem_destroy(&rw_mutex);
    pthread_mutex_destroy(&read_count_mutex);
    for (int i=0;i<4;i++) pthread_mutex_destroy(&lock[i]);
    for (int i=0;i<c;i++) {
        sem_destroy(&group[i]);
        pthread_mutex_destroy(&groupCountLock[i]);
    }
    pthread_mutex_destroy(&out_lock);
    return 0;
}