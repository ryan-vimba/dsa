#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "priority_queue.h"

/*
 * This is a generic priority queue created with an arbitrary but fixed capacity and payload size. It's implemented
 * using a single contiguous array, but is treated like a heap. If the parent is at index i, its left child, if it
 * exists, would be at index (2 * i) + 1, and the right child would be at index (2 * i) + 2. As this is a min-heap,
 * the weight of a parent will always be less than or equal to the weight of its children.
 *
 * To push a new element on the queue, we add the new element to the end of the array and then sift it up the heap,
 * swapping its position with its parent until the min-heap invariant is re-established.
 *
 * To pop an element from the queue, we copy the root node to the output variables, copy the last element to the root
 * position, and then sift the root downward until the min-heap invariant is re-established.
 *
 * Sifting up or down involves comparing the weight of the parent node with that of each of its children, and swapping
 * the parent with the min-weight child unless the parent is already the min-weight node. In the case that both children
 * are equal and smaller than the parent, we swap the parent with the left child.
 */

typedef struct {
    int weight;
    uint8_t payload[];
} pq_node_t;

priority_queue_t* pq_create(size_t capacity, size_t payload_size) {
    priority_queue_t *pq = malloc(sizeof(*pq));
    uint8_t *data = malloc((sizeof(int) + payload_size) * capacity);
    uint8_t *temp_node = malloc(sizeof(int) + payload_size);
    if (pq == NULL || data == NULL || temp_node == NULL) {
        free(data);
        free(temp_node);
        free(pq);
        return NULL;
    }
    pq->stride = sizeof(int) + payload_size;
    pq->payload_size = payload_size;
    pq->capacity = capacity;
    pq->size = 0;
    pq->data = data;
    pq->temp_node = temp_node;
    return pq;
}

bool pq_push(priority_queue_t *pq, int weight, void *payload) {
    if (pq->size >= pq->capacity) return false;
    size_t elem_index = pq->size;
    size_t char_index_weight = elem_index * pq->stride;
    size_t char_index_payload = elem_index * pq->stride + sizeof(int);
    memcpy(&pq->data[char_index_weight], &weight, sizeof(int));
    memcpy(&pq->data[char_index_payload], payload, pq->payload_size);
    pq->size++;

    size_t curr_index = elem_index;
    while (curr_index > 0) {
        size_t parent_index = (elem_index - 1) / 2;
        pq_node_t *parent = (pq_node_t *)&pq->data[parent_index * pq->stride];
        pq_node_t *curr = (pq_node_t *)&pq->data[curr_index * pq->stride];
        if (parent->weight > curr->weight) {
            memcpy(pq->temp_node, parent, pq->stride);
            memcpy(parent, curr, pq->stride);
            memcpy(curr, pq->temp_node, pq->stride);
        } else break;
        curr_index = parent_index;
    }
    return true;
}

bool pq_pop(priority_queue_t *pq, int *weight_out, void *payload_out) {
    if (pq->size == 0) return false;
    memcpy(weight_out, pq->data, sizeof(int));
    memcpy(payload_out, pq->data + sizeof(int), pq->payload_size);
    if (pq->size > 1) {
        memcpy(pq->data, &pq->data[(pq->size - 1) * pq->stride], pq->stride);
    }
    pq->size--;

    size_t parent_index = 0;
    while (1) {
        size_t left_child_index = 2 * parent_index + 1;
        size_t right_child_index = 2 * parent_index + 2;
        size_t swap_index = parent_index;

        if (left_child_index < pq->size) {
            pq_node_t *parent = (pq_node_t *)&pq->data[parent_index * pq->stride];
            pq_node_t *left_child = (pq_node_t *)&pq->data[left_child_index * pq->stride];
            if (parent->weight > left_child->weight) {
                swap_index = left_child_index;
            }
        }
        if (right_child_index < pq->size) {
            pq_node_t *parent = (pq_node_t *)&pq->data[swap_index * pq->stride];
            pq_node_t *right_child = (pq_node_t *)&pq->data[right_child_index * pq->stride];
            if (parent->weight > right_child->weight) {
                swap_index = right_child_index;
            }
        }

        if (swap_index == parent_index) return true;

        memcpy(pq->temp_node, &pq->data[parent_index * pq->stride], pq->stride);
        memcpy(&pq->data[parent_index * pq->stride], &pq->data[swap_index * pq->stride], pq->stride);
        memcpy(&pq->data[swap_index * pq->stride], pq->temp_node, pq->stride);
        parent_index = swap_index;
    }
}

void pq_free(priority_queue_t *pq) {
    if (pq == NULL) return;
    free(pq->data);
    free(pq->temp_node);
    free(pq);
}