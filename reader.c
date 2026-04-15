#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t wrt;
pthread_mutex_t mutex;
int read_count = 0;

void *writer(void *arg) {
    sem_wait(&wrt);

    // --- Critical Section: File Writing ---
    FILE *fp = fopen("data.txt", "r+");
    int val = 0;
    fscanf(fp, "%d", &val); // Read current value
    val += 10;              // Modify
    rewind(fp);             // Go back to start
    fprintf(fp, "%d", val); // Overwrite
    printf("Writer wrote: %d\n", val);
    fclose(fp);
    // --------------------------------------

    sem_post(&wrt);
    return NULL;
}

void *reader(void *arg) {
    pthread_mutex_lock(&mutex);
    read_count++;
    if (read_count == 1)
        sem_wait(&wrt);
    pthread_mutex_unlock(&mutex);

    // --- Critical Section: File Reading ---
    FILE *fp = fopen("data.txt", "r");
    int val;
    fscanf(fp, "%d", &val);
    printf("Reader read: %d\n", val);
    fclose(fp);
    // --------------------------------------

    pthread_mutex_lock(&mutex);
    read_count--;
    if (read_count == 0)
        sem_post(&wrt);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t w1, w2, r1, r2, r3;

    // Initialize the file with a starting value of 0
    FILE *fp = fopen("data.txt", "w");
    fprintf(fp, "%d", 0);
    fclose(fp);

    sem_init(&wrt, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&w1, NULL, writer, NULL);
    pthread_create(&r1, NULL, reader, NULL);
    pthread_create(&r2, NULL, reader, NULL);
    pthread_create(&w2, NULL, writer, NULL);
    pthread_create(&r3, NULL, reader, NULL);

    pthread_join(w1, NULL);
    pthread_join(w2, NULL);
    pthread_join(r1, NULL);
    pthread_join(r2, NULL);
    pthread_join(r3, NULL);

    return 0;
}
