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

void clearList(LinkedList *list) {
    LinkedListNode *node;

    while (list->first != NULL) {
        node = list->first;
        list->first = node->next;
        free(node);
    }
}
