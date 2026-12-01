
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
using namespace std;

int readCount = 0;
int sharedData = 100;

sem_t mutex, rw_mutex;

void* reader(void* arg) {
    int id = *(int*)arg;

    sem_wait(&mutex);
    readCount++;

    if (readCount == 1)
        sem_wait(&rw_mutex);

    sem_post(&mutex);

    cout << "Reader " << id
         << " is reading data: " << sharedData << endl;

    sem_wait(&mutex);
    readCount--;

    if (readCount == 0)
        sem_post(&rw_mutex);

    sem_post(&mutex);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    sem_wait(&rw_mutex);

    sharedData += 10;

    cout << "Writer " << id
         << " updated data: " << sharedData << endl;

    sem_post(&rw_mutex);

    return NULL;
}

int main() {
    pthread_t r[2], w[1];

    int readerID[2] = {1, 2};
    int writerID[1] = {1};

    sem_init(&mutex, 0, 1);
    sem_init(&rw_mutex, 0, 1);

    pthread_create(&r[0], NULL, reader, &readerID[0]);
    pthread_create(&r[1], NULL, reader, &readerID[1]);
    pthread_create(&w[0], NULL, writer, &writerID[0]);

    pthread_join(r[0], NULL);
    pthread_join(r[1], NULL);
    pthread_join(w[0], NULL);

    sem_destroy(&mutex);
    sem_destroy(&rw_mutex);

    cout << "Program completed." << endl;

    return 0;
}
