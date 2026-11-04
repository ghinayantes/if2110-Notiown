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

/* Menjalankan semua tes dan menampilkan ringkasan hasilnya. */
int main(void) {
    testCreateGraph();
    testIsGraphEmpty();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
