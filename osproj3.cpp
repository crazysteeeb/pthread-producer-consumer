/*
    Author: Steve Phillips-Ward
    Date: 2025-06-20
    Course: CSC 360 Operating Systems
    Project: Producer/Consumer Simulation
    Due Date: 2025-06-25
    Instructor: Dr. Siming Liu
*/

#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <atomic>
#include <string>
#include "buffer.h"

using namespace std;

//Global variables
int sim_time; // Simulation time in seconds
int max_sleep; //Max sleep time for threads in seconds
int num_producers; //number of producer threads
int num_consumers; //number of consumer threads
bool show_snapshots = false; //if true, the buffer state will be printed after each operation

//Control variables
atomic<bool> running(true); //Global flag to control the running state of threads
int total_produced = 0; 
int total_consumed = 0; 
int produced_by[100] = {0};
int consumed_by[100] = {0};

/*
    is_prime function
    This function checks if a number is prime.
    Return value = boolean True or false
    Parameters:
        num: The number to check for primality.
    Reference Parameters:
        None
*/
bool is_prime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i * i <= num; ++i)
        if (num % i == 0) return false;
    return true;
}

/*
    Producer thread function
    This function simulates a producer that generates random items and inserts them into the buffer.
    return value = void pointer (for pthread compatibility)
    Parameters:
        param: Pointer to int representhing the thread id.
    Reference Parameters:
        param: The thread id is used to seed the random number generator and track production.
*/
void* producer(void* param) {
    int id = *((int*)param);
    unsigned int seed = time(nullptr) + id;

    while (running) {
        usleep((rand_r(&seed) % max_sleep + 1) * 1000000);
        int item = rand_r(&seed) % 100 + 1;

        if (buffer_insert_item(item)) {
            total_produced++;
            produced_by[id]++;
            if (show_snapshots) {
                cout << "Producer " << pthread_self() << " writes " << item << "\n";
                buffer_print();
            }
        }
    }

    pthread_exit(nullptr);
}
/*
    Consumer thread function
    This function represents a consumer thread that removes items from the buffer and checks for prime numbers
    return value = void pointer (for pthread compatibility)
    Parameters:
        param: Pointer to int representing the thread id.
    Reference Parameters:
        None.
*/
void* consumer(void* param) {
    int id = *((int*)param);
    unsigned int seed = time(nullptr) + id + 1000;

    while (running) {
        usleep((rand_r(&seed) % max_sleep + 1) * 1000000);
        int item;

        if (buffer_remove_item(&item)) {
            total_consumed++;
            consumed_by[id]++;
            cout << "Consumer " << pthread_self() << " reads " << item;
            if (is_prime(item)) cout << "   * * * PRIME * * *";
            cout << endl;
            if (show_snapshots) buffer_print();
        }
    }

    pthread_exit(nullptr);
}

/*
    main function
    This is the entry point for the producer-consumer simulation program.
    Return value = 0 on successful completion, 1 on error
    Parameters:
        argc: Number of command-line arguments
        argv: Array of command-line argument strings
    Reference Parameters:
        None
*/
int main(int argc, char* argv[]) {
    if (argc != 6) {
        cerr << "Usage: " << argv[0] << " <sim_time> <max_sleep> <producers> <consumers> <yes|no>\n";
        return 1;
    }

    sim_time = atoi(argv[1]);
    max_sleep = atoi(argv[2]);
    num_producers = atoi(argv[3]);
    num_consumers = atoi(argv[4]);
    show_snapshots = string(argv[5]) == "yes";
    //Initialize buffer
    buffer_init();
    cout << "Starting Threads...\n";
    if (show_snapshots) buffer_print();
    
    pthread_t producers[num_producers], consumers[num_consumers];
    int producer_ids[num_producers];
    int consumer_ids[num_consumers];
    //Create and assign unique thread IDs for producers
    for (int i = 0; i < num_producers; ++i)
        producer_ids[i] = i + 1;
    //Create and assign unique thread IDs for consumers
    for (int i = 0; i < num_consumers; ++i)
        consumer_ids[i] = i + 1 + num_producers;
    //Launch Producer threads
    for (int i = 0; i < num_producers; i++)
        pthread_create(&producers[i], nullptr, producer, &producer_ids[i]);
    //Launch Consumer threads
    for (int i = 0; i < num_consumers; i++)
        pthread_create(&consumers[i], nullptr, consumer, &consumer_ids[i]);
    //Let simulation run for specified time
    sleep(sim_time);
    //Signal threads to stop
    running = false;
    //Wait for all threads to finish up and join them
    for (int i = 0; i < num_producers; i++)
        pthread_join(producers[i], nullptr);
        
    for (int i = 0; i < num_consumers; i++)
        pthread_join(consumers[i], nullptr);

    buffer_cleanup();

    cout << "\nPRODUCER / CONSUMER SIMULATION COMPLETE\n";
    cout << "=======================================\n";
    cout << "Simulation Time:\t\t" << sim_time << "\n";
    cout << "Maximum Thread Sleep Time:\t" << max_sleep << "\n";
    cout << "Number of Producer Threads:\t" << num_producers << "\n";
    cout << "Number of Consumer Threads:\t" << num_consumers << "\n";
    cout << "Size of Buffer:\t\t\t" << BUFFER_SIZE << "\n\n";

    cout << "Total Number of Items Produced:\t" << total_produced << "\n";
    for (int i = 0; i < num_producers; i++)
        cout << "  Thread " << (i + 1) << ":\t\t\t" << produced_by[i + 1] << "\n";

    cout << "\nTotal Number of Items Consumed:\t" << total_consumed << "\n";
    for (int i = 0; i < num_consumers; i++)
        cout << "  Thread " << (i + 1 + num_producers) << ":\t\t\t" << consumed_by[i + 1 + num_producers] << "\n";

    cout << "\nNumber Of Items Remaining in Buffer:\t" << total_produced - total_consumed << "\n";
    cout << "Number Of Times Buffer Was Full:\t" << get_full_events() << "\n";
    cout << "Number Of Times Buffer Was Empty:\t" << get_empty_events() << "\n";

    return 0;
}
