#include "adt/header/graph/graph.h"

#include <stdio.h>
#include <stdlib.h>

void createGraph(Graph *graph) {
    graph->first = NULL;
}

boolean isGraphEmpty(Graph graph) {
    return graph.first == NULL;
}

GraphVertex *findVertex(Graph graph, int pageId) {
    GraphVertex *vertex = graph.first;

    while (vertex != NULL && vertex->pageId < pageId) {
        vertex = vertex->next;
    }
    if (vertex != NULL && vertex->pageId == pageId) {
        return vertex;
    }
    return NULL;
}

boolean addVertex(Graph *graph, int pageId) {
    GraphVertex **link = &graph->first;
    GraphVertex *vertex;

    if (pageId < 1) {
        return false;
    }

    /* Cari posisi vertex dan tolak ID duplikat sebelum alokasi. */
    while (*link != NULL && (*link)->pageId < pageId) {
        link = &(*link)->next;
    }
    if (*link != NULL && (*link)->pageId == pageId) {
        return false;
    }

    vertex = malloc(sizeof *vertex);
    if (vertex == NULL) {
        return false;
    }
    vertex->pageId = pageId;
    vertex->edges = NULL;
    vertex->next = *link;
    *link = vertex;
    return true;
}

void clearGraph(Graph *graph) {
    GraphVertex *vertex;
    GraphEdge *edge;

    while (graph->first != NULL) {
        vertex = graph->first;
        graph->first = vertex->next;
        while (vertex->edges != NULL) {
            edge = vertex->edges;
            vertex->edges = edge->next;
            free(edge);
        }
        free(vertex);
    }
}
