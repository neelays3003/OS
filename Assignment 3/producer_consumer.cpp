#include <iostream>
#include <pthread.h>
#include <semaphore.h>
using namespace std;

#define SIZE 1

int buffer[SIZE];
int in = 0;
int out = 0;
int buf_count = 0;
int num_producers;
int num_consumers;
int items_per_producer;
int total_consumed = 0;

sem_t mutex;
sem_t not_full;
sem_t not_empty;

void *producer(void *arg){
    int id = *(int *)arg;
    for (int i = 0; i < items_per_producer; i++){
        int item = (id * 100) + i + 1;

        sem_wait(&not_full);
        sem_wait(&mutex);

        buffer[in] = item;
        cout << "Producer " << id << " produced: " << item << "\n";
        in = (in + 1) % SIZE;
        buf_count++;

        sem_post(&mutex);
        sem_post(&not_empty);
    }
    return nullptr;
}

void *consumer(void *arg){
    int id = *(int *)arg;
    int total_items = num_producers * items_per_producer;

    while (true){
        sem_wait(&not_empty);
        sem_wait(&mutex);

        if (total_consumed >= total_items){
            sem_post(&mutex);
            sem_post(&not_empty);
            break;
        }

        int item = buffer[out];
        cout << "Consumer " << id << " consumed: " << item << "\n";
        out = (out + 1) % SIZE;
        buf_count--;
        total_consumed++;

        sem_post(&mutex);
        sem_post(&not_full);
    }
    return nullptr;
}

int main(){
    cout << "Enter number of producers: ";
    cin >> num_producers;

    cout << "Enter number of consumers: ";
    cin >> num_consumers;

    cout << "Enter items per producer: ";
    cin >> items_per_producer;

    pthread_t prod_threads[num_producers];
    pthread_t cons_threads[num_consumers];
    int prod_ids[num_producers];
    int cons_ids[num_consumers];

    sem_init(&mutex, 0, 1);
    sem_init(&not_full, 0, SIZE);
    sem_init(&not_empty, 0, 0);

    for (int i = 0; i < num_consumers; i++){
        cons_ids[i] = i + 1;
        pthread_create(&cons_threads[i], NULL, consumer, &cons_ids[i]);
    }

    for (int i = 0; i < num_producers; i++){
        prod_ids[i] = i + 1;
        pthread_create(&prod_threads[i], NULL, producer, &prod_ids[i]);
    }

    for (int i = 0; i < num_producers; i++){
        pthread_join(prod_threads[i], NULL);
    }

    for (int i = 0; i < num_consumers; i++){
        sem_post(&not_empty);
    }

    for (int i = 0; i < num_consumers; i++){
        pthread_join(cons_threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&not_full);
    sem_destroy(&not_empty);
    
    return 0;
}