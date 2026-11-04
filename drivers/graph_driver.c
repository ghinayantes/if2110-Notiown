#include "adt/header/graph/graph.h"
#include <stdio.h>

static int lulus = 0;
static int gagal = 0;

/* Menampilkan PASS/FAIL dan menghitung hasil pengujian. */
static void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

/* Mengecek inisialisasi graph baru dan inisialisasi ulang graph kosong. */
static void testCreateGraph(void) {
    Graph graph;

    printf("== createGraph ==\n");
    createGraph(&graph);
    cek("first menjadi NULL", graph.first == NULL);
    createGraph(&graph);
    cek("inisialisasi ulang graph kosong", graph.first == NULL);
}

/* Mengecek graph kosong dan graph dengan satu vertex tanpa edge. */
static void testIsGraphEmpty(void) {
    Graph kosong;
    GraphVertex vertex = {1, NULL, NULL};
    Graph berisi = {&vertex};

    printf("== isGraphEmpty ==\n");
    createGraph(&kosong);
    cek("tanpa vertex -> true", isGraphEmpty(kosong));
    cek("pemeriksaan tidak mengubah graph kosong", kosong.first == NULL);
    cek("satu vertex tanpa edge -> false", !isGraphEmpty(berisi));
    cek("pemeriksaan tidak mengubah vertex",
        berisi.first == &vertex && vertex.pageId == 1
        && vertex.edges == NULL && vertex.next == NULL);
}

/* Mengecek pencarian pada rangkaian vertex lokal khusus pengujian. */
static void testFindVertex(void) {
    Graph kosong;
    GraphVertex akhir = {10, NULL, NULL};
    GraphVertex tengah = {2, NULL, &akhir};
    GraphVertex awal = {1, NULL, &tengah};
    Graph graph = {&awal};

    printf("== findVertex ==\n");
    createGraph(&kosong);
    cek("graph kosong menghasilkan NULL", findVertex(kosong, 1) == NULL);
    cek("cari vertex awal", findVertex(graph, 1) == &awal);
    cek("cari vertex tengah", findVertex(graph, 2) == &tengah);
    cek("cari vertex akhir", findVertex(graph, 10) == &akhir);
    cek("ID tidak tersedia menghasilkan NULL", findVertex(graph, 5) == NULL);
    cek("ID melewati vertex akhir menghasilkan NULL", findVertex(graph, 99) == NULL);
    cek("P0 menghasilkan NULL", findVertex(graph, 0) == NULL);
    cek("ID negatif menghasilkan NULL", findVertex(graph, -1) == NULL);
    cek("pencarian tidak mengubah graph",
        graph.first == &awal && awal.next == &tengah
        && tengah.next == &akhir && akhir.next == NULL);
}

/* Mengecek urutan ID dan memastikan vertex baru belum memiliki edge. */
static boolean vertexSesuai(Graph graph, int harap[], int n) {
    const GraphVertex *vertex = graph.first;
    int i;

    for (i = 0; i < n; i++) {
        if (vertex == NULL || vertex->pageId != harap[i] || vertex->edges != NULL) {
            return false;
        }
        vertex = vertex->next;
    }
    return vertex == NULL;
}

/* Mengecek vertex yang ditambahkan acak tetap terurut menurut angka ID. */
static void testAddVertex(void) {
    Graph graph;
    int harap[] = {1, 2, 5, 10};

    printf("== addVertex ==\n");
    createGraph(&graph);
    cek("tambah P5 pada graph kosong", addVertex(&graph, 5));
    cek("tambah P10 di akhir", addVertex(&graph, 10));
    cek("tambah P1 di awal", addVertex(&graph, 1));
    cek("tambah P2 di tengah", addVertex(&graph, 2));
    cek("urutan angka ID: P1, P2, P5, P10", vertexSesuai(graph, harap, 4));
    cek("graph dengan vertex tidak kosong", !isGraphEmpty(graph));
    cek("vertex baru dapat dicari", findVertex(graph, 5) != NULL);
    clearGraph(&graph);
}

/* Mengecek ID invalid dan duplikat ditolak tanpa mengubah graph. */
static void testAddVertexTolak(void) {
    Graph graph;
    GraphVertex *first;
    int harap[] = {1, 2, 10};

    printf("== addVertex: masukan tidak valid ==\n");
    createGraph(&graph);
    cek("P0 ditolak", !addVertex(&graph, 0));
    cek("ID negatif ditolak", !addVertex(&graph, -1));
    cek("graph tetap kosong", isGraphEmpty(graph));
    cek("siapkan tiga vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 10));
    first = graph.first;
    cek("duplikat vertex awal ditolak", !addVertex(&graph, 1));
    cek("duplikat vertex tengah ditolak", !addVertex(&graph, 2));
    cek("duplikat vertex akhir ditolak", !addVertex(&graph, 10));
    cek("P0 pada graph berisi ditolak", !addVertex(&graph, 0));
    cek("graph tidak berubah setelah penolakan",
        graph.first == first && vertexSesuai(graph, harap, 3));
    clearGraph(&graph);
}

/* Mengecek clear graph kosong, satu/banyak vertex, dan penggunaan kembali. */
static void testClearGraph(void) {
    Graph graph;

    printf("== clearGraph ==\n");
    createGraph(&graph);
    clearGraph(&graph);
    clearGraph(&graph);
    cek("clear graph kosong berulang aman", isGraphEmpty(graph));
    cek("tambah satu vertex", addVertex(&graph, 1));
    clearGraph(&graph);
    cek("clear satu vertex menghasilkan graph kosong", graph.first == NULL);
    cek("graph dapat dipakai kembali", addVertex(&graph, 2));
    cek("tambah vertex lain", addVertex(&graph, 10));
    clearGraph(&graph);
    cek("clear seluruh vertex", graph.first == NULL && isGraphEmpty(graph));
    clearGraph(&graph);
    cek("clear ulang setelah pembersihan aman", isGraphEmpty(graph));
}

/* Menjalankan semua tes dan menampilkan ringkasan hasilnya. */
int main(void) {
    testCreateGraph();
    testIsGraphEmpty();
    testFindVertex();
    testAddVertex();
    testAddVertexTolak();
    testClearGraph();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
