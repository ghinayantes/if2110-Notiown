#include "fitur/header/linkpathfitur.h"
#include "adt/header/queue/queue.h"

#include <stdlib.h>

static int maxVertexId(Graph graph) {
    const GraphVertex *vertex;
    int maxId = 0;

    for (vertex = firstVertex(graph); vertex != NULL; vertex = nextVertex(vertex)) {
        if (vertexId(vertex) > maxId) maxId = vertexId(vertex);
    }
    return maxId;
}

static boolean searchBreadthFirst(Graph graph, int source, int target, int *prev) {
    const GraphEdge *edge;
    Queue queue;
    int current, next;

    createQueue(&queue);
    prev[source] = source;
    if (!enqueue(&queue, source)) return false;
    while (!isQueueEmpty(queue) && prev[target] == -1) {
        current = dequeue(&queue);
        for (edge = firstEdge(findVertex(graph, current)); edge != NULL; edge = nextEdge(edge)) {
            next = edgeTargetId(edge);
            if (prev[next] != -1) continue;
            prev[next] = current;
            if (!enqueue(&queue, next)) {
                clearQueue(&queue);
                return false;
            }
        }
    }
    clearQueue(&queue);
    return true;
}

LinkPathStatus findLinkPath(const Workspace *workspace, ID sourceId, ID targetId, int **path, int *count) {
    int source = sourceId.angka;
    int target = targetId.angka;
    int maxId = maxVertexId(workspace->links);
    int *prev;
    int current, i;

    *path = NULL;
    *count = 0;
    if (findVertex(workspace->links, source) == NULL || findVertex(workspace->links, target) == NULL) {
        return LINKPATH_NOT_FOUND;
    }
    prev = malloc((size_t)(maxId + 1) * sizeof *prev);
    if (prev == NULL) return LINKPATH_FAILED;
    for (i = 0; i <= maxId; i++) prev[i] = -1;

    if (!searchBreadthFirst(workspace->links, source, target, prev)) {
        free(prev);
        return LINKPATH_FAILED;
    }
    if (prev[target] == -1) {
        free(prev);
        return LINKPATH_NOT_FOUND;
    }

    for (current = target, i = 1; current != source; current = prev[current]) i++;
    *path = malloc((size_t)i * sizeof **path);
    if (*path == NULL) {
        free(prev);
        return LINKPATH_FAILED;
    }
    *count = i;
    for (current = target; i > 0; current = prev[current]) (*path)[--i] = current;
    free(prev);
    return LINKPATH_OK;
}
