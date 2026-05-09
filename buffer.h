/*
    Author: Steve Phillips-Ward
    Date: 2025-06-20
    Course: CSC 360 Operating Systems
    Project: Producer/Consumer Simulation
    Due Date: 2025-06-25
    Instructor: Dr. Siming Liu
*/

#ifndef _BUFFER_H_DEFINED_
#define _BUFFER_H_DEFINED_
//Data type stored in the buffer
typedef int buffer_item;

#define BUFFER_SIZE 5
/*
Buffer_insert_item: Inserts an item into the buffer.
Return Value:
    bool - true if the item was inserted, false otherwise.
Parameters:
    item - The item to inser 
Reference Parameters:
    None
*/
bool buffer_insert_item(buffer_item item);
/*
Buffer_remove_item: Removes an item from the buffer.
Return Value:
    bool - true if the item was removed, false otherwise.
Parameters:
    item - Pointer to the item to be removed from the buffer.
Reference Parameters:
    item - The item removed from the buffer.
*/
bool buffer_remove_item(buffer_item *item);
/*
Buffer_init: Initializes the buffer and its synchronization primitives.
Return Value:
    None
Parameters:
    None
Reference Parameters:
    None
*/
void buffer_init();
/*
buffer_cleanup: Cleans up the buffer and its synchronization primitives.
Return Value:
    None
Parameters:
    None
Reference Parameters:
    None
*/
void buffer_cleanup();
/*
buffer_print: Prints the current state of the buffer.
Return Value:
    None
Parameters:
    None
Reference Parameters:
    None
*/
void buffer_print();
/*
//Accessor functions to get the current state of the buffer
*/
int get_in_index();
int get_out_index();
int get_count();
int get_full_events();
int get_empty_events();

#endif
