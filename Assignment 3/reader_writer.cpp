#include <iostream>
#include <pthread.h>
#include <semaphore.h>
using namespace std;

int shared_data = 0;
int read_count = 0;
int num_readers;
int num_writers;
int ops_per_thread;

sem_t mutex;        
sem_t write_lock;   

void *reader(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < ops_per_thread; i++) {
        sem_wait(&mutex);
        read_count++;
        if (read_count == 1)
            sem_wait(&write_lock);  
        sem_post(&mutex);

        cout << "Reader " << id << " reads: " << shared_data << "\n";

        sem_wait(&mutex);
        read_count--;
        if (read_count == 0)
            sem_post(&write_lock);  
        sem_post(&mutex);
    }

    return nullptr;
}

void *writer(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < ops_per_thread; i++) {
        sem_wait(&write_lock);

        shared_data = (id * 100) + i + 1;
        cout << "Writer " << id << " writes: " << shared_data << "\n";

        sem_post(&write_lock);
    }

    return nullptr;
}

int main() {
    cout << "Enter number of readers: ";
    cin >> num_readers;

    cout << "Enter number of writers: ";
    cin >> num_writers;

    cout << "Enter operations per thread: ";
    cin >> ops_per_thread;

    pthread_t reader_threads[num_readers];
    pthread_t writer_threads[num_writers];
    int reader_ids[num_readers];
    int writer_ids[num_writers];

    sem_init(&mutex, 0, 1);
    sem_init(&write_lock, 0, 1);

    for (int i = 0; i < num_readers; i++) {
        reader_ids[i] = i + 1;
        pthread_create(&reader_threads[i], NULL, reader, &reader_ids[i]);
    }

    for (int i = 0; i < num_writers; i++) {
        writer_ids[i] = i + 1;
        pthread_create(&writer_threads[i], NULL, writer, &writer_ids[i]);
    }

    for (int i = 0; i < num_readers; i++)
        pthread_join(reader_threads[i], NULL);

    for (int i = 0; i < num_writers; i++)
        pthread_join(writer_threads[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&write_lock);

    cout << "\nFinal shared data value: " << shared_data << "\n";

    return 0;
}