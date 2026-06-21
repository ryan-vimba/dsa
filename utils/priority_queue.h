//
// Created by Ryan Vimba on 6/16/26.
//

#ifndef DSA_PRIORITY_QUEUE_H
#define DSA_PRIORITY_QUEUE_H

#include <stddef.h> // size_t
#include <stdint.h> // uint8_t
#include <stdbool.h> // bool

/*
 * This is a min-heap priority queue. Each element has an integer weight and a fixed-size, user-defined payload.
 * Elements are ordered by weight, smallest to largest. Elements with the same weight are not held to any ordering
 * invariant like FIFO or LIFO.
 */
typedef struct {
    size_t size;            // current size of the queue
    size_t stride;          // bytes of each queue slot
    size_t payload_size;    // bytes of payload per element
    size_t capacity;        // max size of the queue
    uint8_t *temp_node;     // scratch buffer used for swaps (size of one slot)
    uint8_t *data;          // queue buffer containing all elements
} priority_queue_t;

/*
 * Creates a new priority queue that can hold up to 'capacity' elements, each with a payload of `payload_size` bytes.
 * capacity - max number of elements
 * payload_size - bytes per user-defined payload
 * returns - pointer to the priority queue if successful, NULL otherwise
 */
priority_queue_t *pq_create(size_t capacity, size_t payload_size);

/*
 *Pushes a new element onto the queue with the given weight and payload.
 * pq - destination queue for new element
 * weight - weight of new node
 * payload - must be a pointer to user-defined object of size pq->payload_size
 * returns - false of queue is already at capacity, true otherwise
 */
bool pq_push(priority_queue_t *pq, int weight, void *payload);

/*
 * Pops a min-weight element off the queue into the weight_out and payload_out output parameters.
 * pq - source queue to pull the next element from
 * weight_out - location for the popped-element weight
 * payload_out - location for the popped-element payload
 * returns - false if there are no elements to pop, true otherwise
 */
bool pq_pop(priority_queue_t *pq, int *weight_out, void *payload_out);

/*
 * Frees the queue and all its storage
 */
void pq_free(priority_queue_t *pq);

#endif //DSA_PRIORITY_QUEUE_H
