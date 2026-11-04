#include "adt/header/linkedlist/linkedlist.h"

#include <stdio.h>
#include <stdlib.h>

void createList(LinkedList *list) {
    list->first = NULL;
}

boolean isListEmpty(LinkedList list) {
    return list.first == NULL;
}

int listLength(LinkedList list) {
    int length = 0;
    const LinkedListNode *current = list.first;

    while (current != NULL) {
        length++;
        current = current->next;
    }

    return length;
}

boolean insertList(LinkedList *list, struct Block *block, int posisi) {
    LinkedListNode **link = &list->first;
    LinkedListNode *node;
    int urutan = 1;

    if (block == NULL || posisi < 1) {
        return false;
    }

    /* Cari sambungan*/
    while (urutan < posisi && *link != NULL) {
        link = &(*link)->next;
        urutan++;
    }
    if (urutan != posisi) {
        return false;
    }

    /* Alokasi*/
    node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }

    node->block = block;
    node->next = *link;
    *link = node;
    return true;
}

boolean deleteList(LinkedList *list, int posisi, struct Block **block) {
    LinkedListNode **link = &list->first;
    LinkedListNode *node;
    int urutan = 1;

    if (posisi < 1 || block == NULL) {
        return false;
    }

    while (urutan < posisi && *link != NULL) {
        link = &(*link)->next;
        urutan++;
    }
    if (urutan != posisi || *link == NULL) {
        return false;
    }

    node = *link;
    *block = node->block;
    *link = node->next;
    free(node);
    return true;
}

boolean moveList(LinkedList *list, int asal, int tujuan) {
    LinkedListNode **link = &list->first;
    LinkedListNode *node;
    int panjang = listLength(*list);
    int urutan;

    if (asal < 1 || asal > panjang || tujuan < 1 || tujuan > panjang) {
        return false;
    }
    if (asal == tujuan) {
        return true;
    }

    /* Lepas node asal setelah kedua posisi dipastikan valid. */
    for (urutan = 1; urutan < asal; urutan++) {
        link = &(*link)->next;
    }
    node = *link;
    *link = node->next;

    /* Sisipkan kembali berdasarkan posisi akhir, bukan posisi sebelum dilepas. */
    link = &list->first;
    for (urutan = 1; urutan < tujuan; urutan++) {
        link = &(*link)->next;
    }
    node->next = *link;
    *link = node;
    return true;
}

void clearList(LinkedList *list) {
    LinkedListNode *node;

    while (list->first != NULL) {
        node = list->first;
        list->first = node->next;
        free(node);
    }
}
