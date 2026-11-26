#include "adt/header/queue/queue.h"

#include <stdlib.h>

void createQueue(Queue *queue) {
    queue->head = NULL;
    queue->tail = NULL;
}

boolean isQueueEmpty(Queue queue) {
    return queue.head == NULL;
}

boolean enqueue(Queue *queue, int value) {
    QueueNode *node = malloc(sizeof *node);

    if (node == NULL) return false;
    node->value = value;
    node->next = NULL;
    if (queue->tail == NULL) {
        queue->head = node;
    } else {
        queue->tail->next = node;
    }
    queue->tail = node;
    return true;
}

int dequeue(Queue *queue) {
    QueueNode *node = queue->head;
    int value = node->value;

    queue->head = node->next;
    if (queue->head == NULL) queue->tail = NULL;
    free(node);
    return value;
}

void clearQueue(Queue *queue) {
    while (!isQueueEmpty(*queue)) dequeue(queue);
}
