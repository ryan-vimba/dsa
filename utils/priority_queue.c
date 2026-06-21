#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "priority_queue.h"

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