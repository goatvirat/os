
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
using namespace std;

const int capacity = 5;

int buffer[capacity];
int in = 0, out = 0;

sem_t emptySlots, fullSlots;
pthread_mutex_t mutexLock;

void* producer(void*) {
    for (int i = 1; i <= 3; i++) {

        sem_wait(&emptySlots);
        pthread_mutex_lock(&mutexLock);

        buffer[in] = i;
        in = (in + 1) % capacity;

        cout << "Produced: " << i << endl;

        pthread_mutex_unlock(&mutexLock);
        sem_post(&fullSlots);
    }

    return NULL;
}

void* consumer(void*) {
    for (int i = 1; i <= 3; i++) {

        sem_wait(&fullSlots);
        pthread_mutex_lock(&mutexLock);

        int item = buffer[out];
        out = (out + 1) % capacity;

        cout << "Consumed: " << item << endl;

        pthread_mutex_unlock(&mutexLock);
        sem_post(&emptySlots);
    }

    return NULL;
}

int main() {
    pthread_t p, c;

    sem_init(&emptySlots, 0, capacity);
    sem_init(&fullSlots, 0, 0);

    pthread_mutex_init(&mutexLock, NULL);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);

    pthread_mutex_destroy(&mutexLock);

    cout << "All threads completed." << endl;

    return 0;
}
