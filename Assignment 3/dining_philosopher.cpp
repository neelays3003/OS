#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string>
using namespace std;

#define THINKING 0
#define HUNGRY   1
#define EATING   2

int NUM_PHILOSOPHERS;

int *state;
int *phil_ids;
sem_t *self;

sem_t mutex;
sem_t print_mutex;

void safe_print(const string &msg) {
    sem_wait(&print_mutex);
    cout << msg << "\n";
    sem_post(&print_mutex);
}

void test(int i) {
    int left  = (i + NUM_PHILOSOPHERS - 1) % NUM_PHILOSOPHERS;
    int right = (i + 1) % NUM_PHILOSOPHERS;

    if (state[i] == HUNGRY &&
        state[left]  != EATING &&
        state[right] != EATING) {
        state[i] = EATING;
        sem_post(&self[i]);
    }
}

void pick_up_forks(int i) {
    sem_wait(&mutex);
    state[i] = HUNGRY;
    safe_print("Philosopher " + to_string(i + 1) + " is HUNGRY");
    test(i);
    sem_post(&mutex);
    sem_wait(&self[i]);
}

void put_down_forks(int i) {
    int left  = (i + NUM_PHILOSOPHERS - 1) % NUM_PHILOSOPHERS;
    int right = (i + 1) % NUM_PHILOSOPHERS;

    sem_wait(&mutex);
    state[i] = THINKING;
    safe_print("Philosopher " + to_string(i + 1) + " puts down forks and is THINKING");
    test(left);
    test(right);
    sem_post(&mutex);
}

void *philosopher(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < 3; i++) {
        safe_print("Philosopher " + to_string(id + 1) + " is THINKING");
        sleep(1);

        pick_up_forks(id);

        safe_print("Philosopher " + to_string(id + 1) + " is EATING");
        sleep(1);

        put_down_forks(id);
    }

    return nullptr;
}

int main() {
    cout << "Enter number of philosophers: ";
    cin >> NUM_PHILOSOPHERS;

    if (NUM_PHILOSOPHERS < 2) {
        cout << "Need at least 2 philosophers.\n";
        return 1;
    }

    // Dynamic allocation based on user input
    state    = new int[NUM_PHILOSOPHERS];
    phil_ids = new int[NUM_PHILOSOPHERS];
    self     = new sem_t[NUM_PHILOSOPHERS];

    pthread_t *threads = new pthread_t[NUM_PHILOSOPHERS];

    sem_init(&mutex, 0, 1);
    sem_init(&print_mutex, 0, 1);

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        sem_init(&self[i], 0, 0);
        state[i] = THINKING;
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        phil_ids[i] = i;
        pthread_create(&threads[i], NULL, philosopher, &phil_ids[i]);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&print_mutex);
    for (int i = 0; i < NUM_PHILOSOPHERS; i++)
        sem_destroy(&self[i]);

    // Cleanup
    delete[] state;
    delete[] phil_ids;
    delete[] self;
    delete[] threads;

    cout << "\nAll philosophers done.\n";
    return 0;
}