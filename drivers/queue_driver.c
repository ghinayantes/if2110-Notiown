#include "adt/header/queue/queue.h"
#include <stdio.h>

static int lulus = 0;
static int gagal = 0;

static void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

static void testCreateQueue(void) {
    Queue queue;

    createQueue(&queue);
    cek("queue baru kosong", isQueueEmpty(queue));
    cek("head dan tail NULL", queue.head == NULL && queue.tail == NULL);
}

static void testEnqueue(void) {
    Queue queue;

    createQueue(&queue);
    cek("enqueue pertama berhasil", enqueue(&queue, 7));
    cek("head sama dengan tail", queue.head == queue.tail && queue.head->value == 7);
    cek("queue tidak kosong", !isQueueEmpty(queue));
    enqueue(&queue, 3);
    enqueue(&queue, 9);
    cek("elemen baru masuk di belakang", queue.head->value == 7 && queue.tail->value == 9);
    cek("tail tidak punya next", queue.tail->next == NULL);
    clearQueue(&queue);
}

static void testDequeue(void) {
    Queue queue;
    int a, b, c;

    createQueue(&queue);
    enqueue(&queue, 1);
    enqueue(&queue, 2);
    enqueue(&queue, 3);
    a = dequeue(&queue);
    b = dequeue(&queue);
    cek("dequeue mengikuti FIFO", a == 1 && b == 2);
    cek("head pindah ke elemen berikutnya", queue.head == queue.tail && queue.head->value == 3);
    c = dequeue(&queue);
    cek("elemen terakhir keluar", c == 3);
    cek("queue kosong lagi, tail ikut NULL", isQueueEmpty(queue) && queue.tail == NULL);
    enqueue(&queue, 5);
    cek("enqueue setelah kosong", queue.head == queue.tail && dequeue(&queue) == 5);
}

static void testSelangSeling(void) {
    Queue queue;
    int urutan[6];
    int n = 0;

    createQueue(&queue);
    enqueue(&queue, 10);
    enqueue(&queue, 20);
    urutan[n++] = dequeue(&queue);
    enqueue(&queue, 30);
    urutan[n++] = dequeue(&queue);
    enqueue(&queue, 40);
    enqueue(&queue, 50);
    while (!isQueueEmpty(queue)) urutan[n++] = dequeue(&queue);
    cek("enqueue dan dequeue bergantian tetap FIFO",
        n == 5 && urutan[0] == 10 && urutan[1] == 20 && urutan[2] == 30 &&
        urutan[3] == 40 && urutan[4] == 50);
}

static void testClearQueue(void) {
    Queue queue;
    boolean ok = true;
    int i;

    createQueue(&queue);
    clearQueue(&queue);
    cek("clear queue kosong aman", isQueueEmpty(queue));
    for (i = 1; i <= 1000 && ok; i++) ok = enqueue(&queue, i);
    cek("1000 elemen masuk", ok && queue.head->value == 1 && queue.tail->value == 1000);
    clearQueue(&queue);
    cek("clear queue berisi", isQueueEmpty(queue) && queue.tail == NULL);
    cek("dapat dipakai ulang", enqueue(&queue, 42) && dequeue(&queue) == 42);
}

int main(void) {
    testCreateQueue();
    testEnqueue();
    testDequeue();
    testSelangSeling();
    testClearQueue();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
