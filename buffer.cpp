/*
    Author: Steve Phillips-Ward
    Date: 2025-06-20
    Course: CSC 360 Operating Systems
    Project: Producer/Consumer Simulation
    Due Date: 2025-06-25
    Instructor: Dr. Siming Liu
*/

#include "buffer.h"
#include <iostream>
#include <semaphore.h>
#include <pthread.h>
//Buffer storage
buffer_item buffer[BUFFER_SIZE];
//buffer tracking variables
int in = 0;
int out = 0;
int count = 0;
//Stats tracking for full and empty events
int full_events = 0;
int empty_events = 0;
//Semaphores and mutex lock
sem_t empty;
sem_t full;
pthread_mutex_t mutex;
/*
buffer_init: sets up the circular buffer by initializing the semaphores, mutex, and setting all buffer slots to -1 to show they are empty
Return Value:
    None
Parameters:
    None
Reference Parameters:
    None
*/
void buffer_init() {
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, nullptr);
    for (int i = 0; i < BUFFER_SIZE; i++)
        buffer[i] = -1;
}
/*
buffer_cleanup: Tears down the semaphores and mutex to free up resources when the program is done
Return Value:
    None
Parameters:
    None
Reference Parameters:
    None
*/
void buffer_cleanup() {
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);
}
/*
buffer_insert_item: Attempt to insert an item into the buffer. if the buffer is full, the producer will wait. uses a mutex to ensure thread safety.ADJ_OFFSET_SINGLESHOT
Return Value:
    bool - true if the item was inserted, false otherwise
Parameters:
    item - The item to insert into the buffer
Reference Parameters:
    None
*/
bool buffer_insert_item(buffer_item item) {
    if (sem_trywait(&empty) != 0) {
        std::cout << "All buffers full. Producer " << pthread_self() << " waits.\n";
        full_events++;
        sem_wait(&empty);
    }

    pthread_mutex_lock(&mutex);

    if (count == BUFFER_SIZE)
        full_events++;

    buffer[in] = item;
    in = (in + 1) % BUFFER_SIZE;
    count++;

    pthread_mutex_unlock(&mutex);
    sem_post(&full);
    return true;
}
/*
buffer_remove_item: Attempt to remove an item from the buffer. if the buffer is empty, the consumer will wait. uses a mutex to ensure thread safety.
Return Value:
    bool - true if the item was removed, false otherwise
Parameters:
    item - Pointer to the item to be removed from the buffer
Reference Parameters:
    item - The item removed from the buffer
*/
bool buffer_remove_item(buffer_item *item) {
    if (sem_trywait(&full) != 0) {
        std::cout << "All buffers empty. Consumer " << pthread_self() << " waits.\n";
        empty_events++;
        sem_wait(&full);
    }

    pthread_mutex_lock(&mutex);

    if (count == 0)
        empty_events++;

    *item = buffer[out];
    buffer[out] = -1;
    out = (out + 1) % BUFFER_SIZE;
    count--;

    pthread_mutex_unlock(&mutex);
    sem_post(&empty);
    return true;
}
/*
buffer_print: Prints the current state of the buffer, including occupied slots and their indices.
Return Value:
    None
Parameters:
    None
Reference Parameters:
    None
*/
void buffer_print() {
    std::cout << "(buffers occupied: " << count << ")\nbuffers: ";
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (buffer[i] == -1)
            std::cout << " -1 ";
        else
            std::cout << " " << buffer[i] << " ";
    }

    std::cout << "\n         ---- ---- ---- ---- ----\n         ";
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (i == in && i == out && count > 0)
            std::cout << "RW  ";
        else if (i == in && count > 0)
            std::cout << " W  ";
        else if (i == out && count > 0)
            std::cout << " R  ";
        else
            std::cout << "    ";
    }
    std::cout << "\n\n";
}
/*
get_in_index: getter for the current in index position in the buffer
Return Value:
    int - the current in index
Parameters:
    None
Reference Parameters:
    None
*/
int get_in_index() { return in; }
/*
get_out_index: getter for the current out index position in the buffer
Return Value:
    int - the current out index
Parameters:
    None
Reference Parameters:
    None
*/
int get_out_index() { return out; }
/*
get_count: getter for the current count of items in the buffer
Return Value:
    int - the current count of items in the buffer
Parameters:
    None
Reference Parameters:
    None
*/
int get_count() { return count; }
/*
get_full_events: getter for the number of full events that have occurred
Return Value:
    int - the number of full events
Parameters:
    None
Reference Parameters:
    None
*/
int get_full_events() { return full_events; }
/*
get_empty_events: getter for the number of empty events that have occurred
Return Value:
    int - the number of empty events
Parameters:
    None
Reference Parameters:
    None
*/
int get_empty_events() { return empty_events; }
