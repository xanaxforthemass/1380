#include <assert.h>
#include <pthread.h>
#include <stdio.h>

#define ARRAY_SIZE 2000
pthread_mutex_t mutex;
int shared_int = 0;


typedef struct Task {
    int *arr;
    int start;
    int end;
    int sum;
} Task;

void *counter_no_mutex(void *arg);
void *counter_with_mutex(void *arg);
void *sum_slice(void *arg);

int main(void) {
    pthread_t thread1, thread2;

    // Mutex intentionally left out to demonstrate undefined behavior
    if (pthread_create(&thread1, NULL, counter_no_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to create thread 1\n");
        return 1;
    }

    if (pthread_create(&thread2, NULL, counter_no_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to create thread 2\n");
        return 1;
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Shared int without mutex (intentional data race): %d\n", shared_int);

    // Reset the shared variable for test with mutex
    shared_int = 0;

    pthread_mutex_init(&mutex, NULL);

    if (pthread_create(&thread1, NULL, counter_with_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to create thread 1\n");
        return 1;
    }

    if (pthread_create(&thread2, NULL, counter_with_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to create thread 2\n");
        return 1;
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Shared int with mutex: %d\n", shared_int);

    assert(shared_int == 2000000);
    
    pthread_mutex_destroy(&mutex);

    int arr[ARRAY_SIZE];

    for (int i = 0; i < 2000; i++) {
        arr[i] = i;
    }

    pthread_t thread3;
    pthread_t thread4;

    // ARRAY_SIZE constant was used to make it easier to dynamically change array size for this demo.
    Task task1 = {
        arr,
        0,
        ARRAY_SIZE / 2,
        0
    };

    Task task2 = {
        arr,
        ARRAY_SIZE / 2,
        ARRAY_SIZE,
        0
    };

    if (pthread_create(&thread3, NULL, sum_slice, &task1) != 0) {
        fprintf(stderr, "Failed to create thread 3\n");
        return 1;
    }   

    if (pthread_create(&thread4, NULL, sum_slice, &task2) != 0) {
        fprintf(stderr, "Failed to create thread 4\n");
        return 1;
    }

    pthread_join(thread3, NULL);
    pthread_join(thread4, NULL);

    int sequential_total = 0;

    for (int i = 0; i < 2000; i++) {
        sequential_total += arr[i];
    }

    printf("Sum of indices 0-999: %d\n", task1.sum);
    printf("Sum of indices 1000-1999: %d\n", task2.sum);

    printf("Sum of whole array (parallel): %d\n", task1.sum + task2.sum);
    printf("Sum of whole array (sequential): %d\n", sequential_total);

    return 0;
}

void *counter_no_mutex(void *arg) {
    // We are not using a parameter, so this was explicitly casted as void.
    (void)arg;

    for (int i = 0; i < 1000000; i++) {
        shared_int++;
    }
    return NULL;
}

void *counter_with_mutex(void *arg) {
    // Same as before. We are not using a parameter, so this was explicitly casted as void.
    (void)arg;

    for (int i = 0; i < 1000000; i++) {
        pthread_mutex_lock(&mutex);
        shared_int++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *sum_slice(void *arg) {
    Task *task = arg;

    for (int i = task->start; i < task->end; i++) {
        task->sum += task->arr[i];
    }
    return NULL;
}