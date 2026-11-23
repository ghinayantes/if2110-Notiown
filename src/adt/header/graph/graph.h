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
   Edge menyimpan ID target yang terdaftar, unik per source, dan terurut.
   Self-link dilarang; cycle diperbolehkan. */

/* Membentuk graph kosong.
   I.S. graph tidak NULL; *graph belum diinisialisasi atau sudah kosong.
   F.S. graph->first == NULL. Bukan operasi pembebasan vertex/edge. */
void createGraph(Graph *graph);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan true jika tidak ada vertex, false jika ada. Graph tidak berubah. */
boolean isGraphEmpty(Graph graph);

/* Selector hanya membaca; referensi berlaku selama node belum dibebaskan. */

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan vertex pertama, atau NULL jika graph kosong. */
const GraphVertex *firstVertex(Graph graph);

/* I.S. vertex NULL atau menunjuk vertex yang masih tersedia.
   Mengembalikan vertex berikutnya, atau NULL pada akhir rangkaian/input NULL. */
const GraphVertex *nextVertex(const GraphVertex *vertex);

/* I.S. vertex menunjuk vertex yang masih tersedia.
   Mengembalikan ID halaman vertex. */
int vertexId(const GraphVertex *vertex);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan vertex pertama, atau NULL jika graph kosong. */
const GraphVertex *firstVertex(Graph graph);

/* I.S. vertex NULL atau menunjuk vertex valid.
   Mengembalikan vertex berikutnya, atau NULL jika tidak ada. */
const GraphVertex *nextVertex(const GraphVertex *vertex);

/* I.S. vertex tidak NULL dan menunjuk vertex valid.
   Mengembalikan ID halaman milik vertex. */
int vertexId(const GraphVertex *vertex);

/* I.S. vertex NULL atau menunjuk vertex valid.
   Mengembalikan outgoing edge pertama, atau NULL jika tidak ada. */
const GraphEdge *firstEdge(const GraphVertex *vertex);

/* I.S. edge NULL atau menunjuk edge valid.
   Mengembalikan edge berikutnya, atau NULL jika tidak ada. */
const GraphEdge *nextEdge(const GraphEdge *edge);

/* I.S. edge tidak NULL dan menunjuk edge valid.
   Mengembalikan ID target edge. */
int edgeTargetId(const GraphEdge *edge);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan referensi vertex pageId, atau NULL jika tidak tersedia.
   Graph tidak berubah. Referensi berlaku selama vertex belum dibebaskan. */
GraphVertex *findVertex(Graph graph, int pageId);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan referensi vertex dengan pageId tersebut, atau NULL jika tidak ada.
   Graph tidak berubah; referensi hanya berlaku selama vertex belum dibebaskan. */
GraphVertex *findVertex(Graph graph, int pageId);

/* Menambahkan vertex tanpa edge sesuai urutan angka ID.
   I.S. graph tidak NULL; *graph sudah diinisialisasi dan valid.
   F.S. ID positif, belum terdaftar, dan alokasi berhasil: hasil true, vertex ditambahkan.
        Jika gagal, hasil false dan graph tidak berubah. P0 ditolak. */
boolean addVertex(Graph *graph, int pageId);

/* I.S. graph sudah diinisialisasi dan valid.
   Mengembalikan true jika edge sourceId -> targetId ada, false jika tidak ada.
   Graph tidak berubah; arah sebaliknya tidak otomatis dianggap ada. */
boolean hasEdge(Graph graph, int sourceId, int targetId);

/* Menambahkan edge sesuai urutan angka ID target.
   I.S. graph tidak NULL; *graph sudah diinisialisasi dan valid.
   F.S. Kedua vertex tersedia, berbeda, edge belum ada, dan alokasi berhasil:
        edge ditambahkan dan hasil true. Jika gagal, hasil false; graph tetap. */
boolean addEdge(Graph *graph, int sourceId, int targetId);

/* Menghapus satu edge tanpa menghapus vertex.
   I.S. graph tidak NULL; *graph sudah diinisialisasi dan valid.
   F.S. Jika edge tersedia, node edge dibebaskan dan hasil true.
        Jika tidak tersedia, hasil false dan graph tidak berubah. */
boolean deleteEdge(Graph *graph, int sourceId, int targetId);

/* Menghapus vertex beserta seluruh incoming/outgoing edge.
   I.S. graph tidak NULL; *graph valid; seluruh node dimiliki graph dan dialokasikan dinamis.
   F.S. Jika vertex tersedia, node terkait dibebaskan dan hasil true.
        Jika tidak tersedia, hasil false; graph tetap. Edge lain tidak berubah.
        Referensi ke node yang dihapus tidak berlaku lagi. */
boolean deleteVertex(Graph *graph, int pageId);

/* Membebaskan seluruh vertex dan edge.
   I.S. graph tidak NULL; *graph valid; seluruh node dialokasikan dinamis
        dan hanya dimiliki graph ini, bukan node lokal driver.
   F.S. Semua node dibebaskan; graph->first == NULL. Referensi node lama tidak berlaku.
        Aman dipanggil berulang pada graph kosong. */
void clearGraph(Graph *graph);

#endif
