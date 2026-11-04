#ifndef GRAPH_H
#define GRAPH_H

#include "boolean.h"

typedef struct GraphEdge {
    int targetId;
    struct GraphEdge *next;
} GraphEdge;

typedef struct GraphVertex {
    int pageId;
    GraphEdge *edges;
    struct GraphVertex *next;
} GraphVertex;

typedef struct {
    GraphVertex *first;
} Graph;

/* Graph kosong memiliki first == NULL.
   Vertex menyimpan ID halaman; edge menyimpan ID target link berarah. */

/* Membentuk graph kosong.
   I.S. graph tidak NULL; *graph belum diinisialisasi atau sudah kosong.
   F.S. graph->first == NULL. Bukan operasi pembebasan vertex/edge. */
void createGraph(Graph *graph);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan true jika tidak ada vertex, false jika ada. Graph tidak berubah. */
boolean isGraphEmpty(Graph graph);

#endif
