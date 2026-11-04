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

/* Graph kosong memiliki first == NULL; rangkaian vertex/edge berakhir pada NULL.
   Vertex menyimpan ID halaman positif dan unik, diurutkan menurut angka ID.
   Graph memiliki node; jangan membuat dua pemilik dengan menyalinnya.
   Edge menyimpan ID target link berarah. */

/* Membentuk graph kosong.
   I.S. graph tidak NULL; *graph belum diinisialisasi atau sudah kosong.
   F.S. graph->first == NULL. Bukan operasi pembebasan vertex/edge. */
void createGraph(Graph *graph);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan true jika tidak ada vertex, false jika ada. Graph tidak berubah. */
boolean isGraphEmpty(Graph graph);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan referensi vertex dengan pageId tersebut, atau NULL jika tidak ada.
   Graph tidak berubah; referensi hanya berlaku selama vertex belum dibebaskan. */
GraphVertex *findVertex(Graph graph, int pageId);

/* Menambahkan vertex tanpa edge sesuai urutan angka ID.
   I.S. graph tidak NULL; *graph sudah diinisialisasi dan valid.
   F.S. ID positif, belum terdaftar, dan alokasi berhasil: hasil true, vertex ditambahkan.
        Jika gagal, hasil false dan graph tidak berubah. P0 ditolak. */
boolean addVertex(Graph *graph, int pageId);

/* Membebaskan seluruh vertex dan edge.
   I.S. graph tidak NULL; *graph valid; seluruh node dialokasikan dinamis
        dan hanya dimiliki graph ini, bukan node lokal driver.
   F.S. Semua node dibebaskan; graph->first == NULL. Referensi node lama tidak berlaku.
        Aman dipanggil berulang pada graph kosong. */
void clearGraph(Graph *graph);

#endif
