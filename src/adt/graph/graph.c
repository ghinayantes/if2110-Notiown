#include "adt/header/graph/graph.h"

#include <stdio.h>

void createGraph(Graph *graph) {
    graph->first = NULL;
}

boolean isGraphEmpty(Graph graph) {
    return graph.first == NULL;
}
