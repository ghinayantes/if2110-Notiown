#include "adt/header/graph/graph.h"

#include <stdio.h>
#include <stdlib.h>

void createGraph(Graph *graph) {
    graph->first = NULL;
}

boolean isGraphEmpty(Graph graph) {
    return graph.first == NULL;
}

const GraphVertex *firstVertex(Graph graph) {
    return graph.first;
}

const GraphVertex *nextVertex(const GraphVertex *vertex) {
    return vertex == NULL ? NULL : vertex->next;
}

int vertexId(const GraphVertex *vertex) {
    return vertex->pageId;
}

const GraphEdge *firstEdge(const GraphVertex *vertex) {
    return vertex == NULL ? NULL : vertex->edges;
}

const GraphEdge *nextEdge(const GraphEdge *edge) {
    return edge == NULL ? NULL : edge->next;
}

int edgeTargetId(const GraphEdge *edge) {
    return edge->targetId;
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

boolean hasEdge(Graph graph, int sourceId, int targetId) {
    GraphVertex *source = findVertex(graph, sourceId);
    GraphEdge *edge;

    if (source == NULL) {
        return false;
    }
    edge = source->edges;
    while (edge != NULL && edge->targetId < targetId) {
        edge = edge->next;
    }
    return edge != NULL && edge->targetId == targetId;
}

boolean addEdge(Graph *graph, int sourceId, int targetId) {
    GraphVertex *source = findVertex(*graph, sourceId);
    GraphEdge **link;
    GraphEdge *edge;

    if (source == NULL || sourceId == targetId || findVertex(*graph, targetId) == NULL) {
        return false;
    }
    link = &source->edges;
    while (*link != NULL && (*link)->targetId < targetId) {
        link = &(*link)->next;
    }
    if (*link != NULL && (*link)->targetId == targetId) {
        return false;
    }

    edge = malloc(sizeof *edge);
    if (edge == NULL) {
        return false;
    }
    edge->targetId = targetId;
    edge->next = *link;
    *link = edge;
    return true;
}

boolean deleteEdge(Graph *graph, int sourceId, int targetId) {
    GraphVertex *source = findVertex(*graph, sourceId);
    GraphEdge **link;
    GraphEdge *edge;

    if (source == NULL) {
        return false;
    }
    link = &source->edges;
    while (*link != NULL && (*link)->targetId < targetId) {
        link = &(*link)->next;
    }
    if (*link == NULL || (*link)->targetId != targetId) {
        return false;
    }

    edge = *link;
    *link = edge->next;
    free(edge);
    return true;
}

boolean deleteVertex(Graph *graph, int pageId) {
    GraphVertex **link = &graph->first;
    GraphVertex *vertex;
    GraphVertex *current;
    GraphEdge **edgeLink;
    GraphEdge *edge;

    while (*link != NULL && (*link)->pageId < pageId) {
        link = &(*link)->next;
    }
    if (*link == NULL || (*link)->pageId != pageId) {
        return false;
    }

    vertex = *link;
    *link = vertex->next;

    current = graph->first;
    while (current != NULL) {
        edgeLink = &current->edges;
        while (*edgeLink != NULL && (*edgeLink)->targetId < pageId) {
            edgeLink = &(*edgeLink)->next;
        }
        if (*edgeLink != NULL && (*edgeLink)->targetId == pageId) {
            edge = *edgeLink;
            *edgeLink = edge->next;
            free(edge);
        }
        current = current->next;
    }

    while (vertex->edges != NULL) {
        edge = vertex->edges;
        vertex->edges = edge->next;
        free(edge);
    }
    free(vertex);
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
