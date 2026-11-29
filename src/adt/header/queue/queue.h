#ifndef QUEUE_H
#define QUEUE_H

#include "boolean.h"

typedef struct QueueNode {
    int value;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
    QueueNode *tail;
} Queue;

/* Memmbuat queue kosong*/
void createQueue(Queue *queue);

boolean isQueueEmpty(Queue queue);

/* Menambah value di belakang( false jika alokasi gagal) */
boolean enqueue(Queue *queue, int value);

/* Mengambil value terdepan dgn catatan queue tidak boleh kosong */
int dequeue(Queue *queue);

void clearQueue(Queue *queue);

#endif
