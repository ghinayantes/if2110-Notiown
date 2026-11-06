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
    cek("first menjadi NULL", firstVertex(graph) == NULL);
    createGraph(&graph);
    cek("inisialisasi ulang graph kosong", firstVertex(graph) == NULL);
}

/* Mengecek graph kosong dan graph dengan satu vertex tanpa edge. */
static void testIsGraphEmpty(void) {
    Graph kosong;
    GraphVertex vertex = {1, NULL, NULL};
    Graph berisi = {&vertex};

    printf("== isGraphEmpty ==\n");
    createGraph(&kosong);
    cek("tanpa vertex -> true", isGraphEmpty(kosong));
    cek("pemeriksaan tidak mengubah graph kosong", firstVertex(kosong) == NULL);
    cek("satu vertex tanpa edge -> false", !isGraphEmpty(berisi));
    cek("pemeriksaan tidak mengubah vertex",
        firstVertex(berisi) == &vertex && vertexId(&vertex) == 1
        && firstEdge(&vertex) == NULL && nextVertex(&vertex) == NULL);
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
        firstVertex(graph) == &awal && nextVertex(&awal) == &tengah
        && nextVertex(&tengah) == &akhir && nextVertex(&akhir) == NULL);
}

/* Mengecek keenam selector, akhir penelusuran, dan input pointer NULL. */
static void testSelectors(void) {
    Graph kosong;
    GraphEdge edgeAkhir = {10, NULL};
    GraphEdge edgeAwal = {2, &edgeAkhir};
    GraphVertex akhir = {10, NULL, NULL};
    GraphVertex tengah = {2, NULL, &akhir};
    GraphVertex awal = {1, &edgeAwal, &tengah};
    Graph graph = {&awal};

    printf("== selector ==\n");
    createGraph(&kosong);
    cek("firstVertex graph kosong -> NULL", firstVertex(kosong) == NULL);
    cek("firstVertex menunjuk vertex pertama", firstVertex(graph) == &awal);
    cek("nextVertex menunjuk vertex berikutnya", nextVertex(&awal) == &tengah);
    cek("nextVertex terakhir -> NULL", nextVertex(&akhir) == NULL);
    cek("vertexId membaca ID halaman", vertexId(&awal) == 1
        && vertexId(&tengah) == 2 && vertexId(&akhir) == 10);
    cek("firstEdge menunjuk outgoing edge pertama", firstEdge(&awal) == &edgeAwal);
    cek("firstEdge tanpa outgoing edge -> NULL", firstEdge(&akhir) == NULL);
    cek("nextEdge menunjuk edge berikutnya", nextEdge(&edgeAwal) == &edgeAkhir);
    cek("nextEdge terakhir -> NULL", nextEdge(&edgeAkhir) == NULL);
    cek("edgeTargetId membaca ID target", edgeTargetId(&edgeAwal) == 2
        && edgeTargetId(&edgeAkhir) == 10);
    cek("nextVertex NULL -> NULL", nextVertex(NULL) == NULL);
    cek("firstEdge NULL -> NULL", firstEdge(NULL) == NULL);
    cek("nextEdge NULL -> NULL", nextEdge(NULL) == NULL);
}

/* Mengecek urutan ID dan memastikan vertex baru belum memiliki edge. */
static boolean vertexSesuai(Graph graph, int harap[], int n) {
    const GraphVertex *vertex = firstVertex(graph);
    int i;

    for (i = 0; i < n; i++) {
        if (vertex == NULL || vertexId(vertex) != harap[i] || firstEdge(vertex) != NULL) {
            return false;
        }
        vertex = nextVertex(vertex);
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
    const GraphVertex *first;
    int harap[] = {1, 2, 10};

    printf("== addVertex: masukan tidak valid ==\n");
    createGraph(&graph);
    cek("P0 ditolak", !addVertex(&graph, 0));
    cek("ID negatif ditolak", !addVertex(&graph, -1));
    cek("graph tetap kosong", isGraphEmpty(graph));
    cek("siapkan tiga vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 10));
    first = firstVertex(graph);
    cek("duplikat vertex awal ditolak", !addVertex(&graph, 1));
    cek("duplikat vertex tengah ditolak", !addVertex(&graph, 2));
    cek("duplikat vertex akhir ditolak", !addVertex(&graph, 10));
    cek("P0 pada graph berisi ditolak", !addVertex(&graph, 0));
    cek("graph tidak berubah setelah penolakan",
        firstVertex(graph) == first && vertexSesuai(graph, harap, 3));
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
    cek("clear satu vertex menghasilkan graph kosong", firstVertex(graph) == NULL);
    cek("graph dapat dipakai kembali", addVertex(&graph, 2));
    cek("tambah vertex lain", addVertex(&graph, 10));
    clearGraph(&graph);
    cek("clear seluruh vertex", firstVertex(graph) == NULL && isGraphEmpty(graph));
    clearGraph(&graph);
    cek("clear ulang setelah pembersihan aman", isGraphEmpty(graph));
}

/* Mengecek LINKS melalui outgoing edge, tanpa membuat salinan daftar. */
static boolean linksSesuai(Graph graph, int sourceId, int harap[], int n) {
    const GraphVertex *source = findVertex(graph, sourceId);
    const GraphEdge *edge;
    int i;

    if (source == NULL) {
        return false;
    }
    edge = firstEdge(source);
    for (i = 0; i < n; i++) {
        if (edge == NULL || edgeTargetId(edge) != harap[i]) {
            return false;
        }
        edge = nextEdge(edge);
    }
    return edge == NULL;
}

/* Mengecek BACKLINKS dengan menelusuri vertex terurut dan hasEdge. */
static boolean backlinksSesuai(Graph graph, int targetId, int harap[], int n) {
    const GraphVertex *vertex = firstVertex(graph);
    int i = 0;

    while (vertex != NULL) {
        if (hasEdge(graph, vertexId(vertex), targetId)) {
            if (i >= n || vertexId(vertex) != harap[i]) {
                return false;
            }
            i++;
        }
        vertex = nextVertex(vertex);
    }
    return i == n;
}

/* Mengecek pencarian edge, arah link, dan graph yang belum memiliki edge. */
static void testHasEdge(void) {
    Graph graph;

    printf("== hasEdge ==\n");
    createGraph(&graph);
    cek("graph kosong tidak memiliki edge", !hasEdge(graph, 1, 2));
    cek("siapkan dua vertex", addVertex(&graph, 1) && addVertex(&graph, 2));
    cek("vertex tanpa edge menghasilkan false", !hasEdge(graph, 1, 2));
    cek("tambah P1 -> P2", addEdge(&graph, 1, 2));
    cek("edge yang tersedia ditemukan", hasEdge(graph, 1, 2));
    cek("arah balik tidak otomatis ada", !hasEdge(graph, 2, 1));
    cek("source tidak tersedia menghasilkan false", !hasEdge(graph, 99, 2));
    cek("target tidak tersedia menghasilkan false", !hasEdge(graph, 1, 99));
    cek("P0 dan ID negatif menghasilkan false",
        !hasEdge(graph, 0, 2) && !hasEdge(graph, 1, 0)
        && !hasEdge(graph, -1, 2) && !hasEdge(graph, 1, -1));
    cek("self-link tidak ditemukan", !hasEdge(graph, 1, 1));
    cek("pencarian berulang tidak menghapus edge", hasEdge(graph, 1, 2));
    clearGraph(&graph);
}

/* Mengecek edge terurut, cycle, serta penelusuran LINKS dan BACKLINKS. */
static void testAddEdge(void) {
    Graph graph;
    int links[] = {2, 5, 10};
    int keSatu[] = {2, 10};
    int keDua[] = {1, 5};

    printf("== addEdge ==\n");
    createGraph(&graph);
    cek("siapkan empat vertex", addVertex(&graph, 10) && addVertex(&graph, 2)
        && addVertex(&graph, 1) && addVertex(&graph, 5));
    cek("LINKS kosong sebelum ada edge", linksSesuai(graph, 1, NULL, 0));
    cek("BACKLINKS kosong sebelum ada edge", backlinksSesuai(graph, 1, NULL, 0));
    cek("tambah target P10", addEdge(&graph, 1, 10));
    cek("tambah target P2 di awal", addEdge(&graph, 1, 2));
    cek("tambah target P5 di tengah", addEdge(&graph, 1, 5));
    cek("LINKS terurut P2, P5, P10", linksSesuai(graph, 1, links, 3));
    cek("link dua arah diperbolehkan", addEdge(&graph, 2, 1));
    cek("cycle P1 -> P2 -> P1 tetap ada", hasEdge(graph, 1, 2) && hasEdge(graph, 2, 1));
    cek("tambah P10 -> P1", addEdge(&graph, 10, 1));
    cek("tambah P5 -> P2", addEdge(&graph, 5, 2));
    cek("BACKLINKS P1 terurut P2, P10", backlinksSesuai(graph, 1, keSatu, 2));
    cek("BACKLINKS P2 terurut P1, P5", backlinksSesuai(graph, 2, keDua, 2));
    cek("penelusuran tidak mengubah outgoing edge", linksSesuai(graph, 1, links, 3));
    clearGraph(&graph);
}

/* Mengecek edge invalid dan duplikat ditolak tanpa mengubah graph. */
static void testAddEdgeTolak(void) {
    Graph graph;
    const GraphVertex *first;
    int harap[] = {2};

    printf("== addEdge: masukan tidak valid ==\n");
    createGraph(&graph);
    cek("edge pada graph kosong ditolak", !addEdge(&graph, 1, 2));
    cek("siapkan tiga vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 10));
    cek("siapkan edge P1 -> P2", addEdge(&graph, 1, 2));
    first = firstVertex(graph);
    cek("self-link ditolak", !addEdge(&graph, 1, 1));
    cek("edge duplikat ditolak", !addEdge(&graph, 1, 2));
    cek("source tidak tersedia ditolak", !addEdge(&graph, 99, 2));
    cek("target tidak tersedia ditolak", !addEdge(&graph, 1, 99));
    cek("P0 sebagai source ditolak", !addEdge(&graph, 0, 2));
    cek("P0 sebagai target ditolak", !addEdge(&graph, 1, 0));
    cek("source negatif ditolak", !addEdge(&graph, -1, 2));
    cek("target negatif ditolak", !addEdge(&graph, 1, -1));
    cek("graph tetap setelah penolakan", firstVertex(graph) == first
        && linksSesuai(graph, 1, harap, 1) && linksSesuai(graph, 2, NULL, 0)
        && linksSesuai(graph, 10, NULL, 0));
    clearGraph(&graph);
}

/* Mengecek hapus edge tengah, akhir, awal, dan satu-satunya edge. */
static void testDeleteEdge(void) {
    Graph graph;
    int tiga[] = {2, 5, 10};
    int dua[] = {2, 5};
    int satu[] = {5};

    printf("== deleteEdge ==\n");
    createGraph(&graph);
    cek("siapkan lima vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 3) && addVertex(&graph, 5) && addVertex(&graph, 10));
    cek("siapkan outgoing edge P1", addEdge(&graph, 1, 2) && addEdge(&graph, 1, 3)
        && addEdge(&graph, 1, 5) && addEdge(&graph, 1, 10));
    cek("siapkan edge arah balik dan edge lain", addEdge(&graph, 2, 1)
        && addEdge(&graph, 5, 10));
    cek("hapus edge tengah P1 -> P3", deleteEdge(&graph, 1, 3));
    cek("urutan setelah hapus tengah", linksSesuai(graph, 1, tiga, 3));
    cek("hapus edge akhir P1 -> P10", deleteEdge(&graph, 1, 10));
    cek("urutan setelah hapus akhir", linksSesuai(graph, 1, dua, 2));
    cek("hapus edge awal P1 -> P2", deleteEdge(&graph, 1, 2));
    cek("urutan setelah hapus awal", linksSesuai(graph, 1, satu, 1));
    cek("hapus satu-satunya outgoing edge", deleteEdge(&graph, 1, 5));
    cek("LINKS P1 kembali kosong", linksSesuai(graph, 1, NULL, 0));
    cek("arah balik dan edge lain tetap ada", hasEdge(graph, 2, 1) && hasEdge(graph, 5, 10));
    cek("vertex tidak ikut dihapus", findVertex(graph, 1) != NULL
        && findVertex(graph, 2) != NULL && findVertex(graph, 3) != NULL
        && findVertex(graph, 5) != NULL && findVertex(graph, 10) != NULL);
    cek("edge yang dihapus dapat ditambahkan lagi", addEdge(&graph, 1, 2));
    clearGraph(&graph);
}

/* Mengecek edge tidak tersedia tidak merusak edge yang masih ada. */
static void testDeleteEdgeTolak(void) {
    Graph graph;
    int harap[] = {2};

    printf("== deleteEdge: masukan tidak valid ==\n");
    createGraph(&graph);
    cek("hapus edge pada graph kosong ditolak", !deleteEdge(&graph, 1, 2));
    cek("siapkan tiga vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 10));
    cek("siapkan P1 -> P2", addEdge(&graph, 1, 2));
    cek("edge yang tidak ada ditolak", !deleteEdge(&graph, 1, 10));
    cek("source tidak tersedia ditolak", !deleteEdge(&graph, 99, 2));
    cek("target tidak tersedia ditolak", !deleteEdge(&graph, 1, 99));
    cek("self-link ditolak", !deleteEdge(&graph, 1, 1));
    cek("P0 ditolak", !deleteEdge(&graph, 0, 2) && !deleteEdge(&graph, 1, 0));
    cek("ID negatif ditolak", !deleteEdge(&graph, -1, 2) && !deleteEdge(&graph, 1, -1));
    cek("outgoing edge tetap utuh", linksSesuai(graph, 1, harap, 1));
    clearGraph(&graph);
}

/* Mengecek penghapusan vertex membersihkan link terkait, bukan link lain. */
static void testDeleteVertex(void) {
    Graph graph;
    int keSepuluh[] = {10};
    int keLima[] = {5};
    int dua[] = {1, 5};
    int satu[] = {5};

    printf("== deleteVertex ==\n");
    createGraph(&graph);
    cek("siapkan empat vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 5) && addVertex(&graph, 10));
    cek("siapkan incoming/outgoing edge P2", addEdge(&graph, 1, 2)
        && addEdge(&graph, 2, 1) && addEdge(&graph, 2, 5)
        && addEdge(&graph, 5, 2) && addEdge(&graph, 10, 2));
    cek("siapkan edge yang tidak terkait P2", addEdge(&graph, 1, 10) && addEdge(&graph, 10, 5));
    cek("hapus vertex tengah P2", deleteVertex(&graph, 2));
    cek("P2 tidak ditemukan lagi", findVertex(graph, 2) == NULL);
    cek("incoming edge P2 seluruhnya hilang", backlinksSesuai(graph, 2, NULL, 0));
    cek("outgoing edge P2 hilang", !hasEdge(graph, 2, 1) && !hasEdge(graph, 2, 5));
    cek("P1 -> P10 tetap ada", linksSesuai(graph, 1, keSepuluh, 1));
    cek("P10 -> P5 tetap ada", linksSesuai(graph, 10, keLima, 1));
    cek("P5 tidak memiliki outgoing edge lagi", linksSesuai(graph, 5, NULL, 0));
    cek("hapus vertex akhir P10", deleteVertex(&graph, 10));
    cek("vertex tersisa terurut dan semua edge terkait hilang", vertexSesuai(graph, dua, 2));
    cek("hapus vertex awal P1", deleteVertex(&graph, 1));
    cek("tersisa P5 tanpa edge", vertexSesuai(graph, satu, 1));
    cek("hapus satu-satunya vertex", deleteVertex(&graph, 5));
    cek("graph kembali kosong", isGraphEmpty(graph));
    clearGraph(&graph);
}

/* Mengecek ID vertex invalid ditolak tanpa mengubah vertex atau edge. */
static void testDeleteVertexTolak(void) {
    Graph graph;
    const GraphVertex *first;
    int harap[] = {2};
    int sumber[] = {1};

    printf("== deleteVertex: masukan tidak valid ==\n");
    createGraph(&graph);
    cek("hapus vertex pada graph kosong ditolak", !deleteVertex(&graph, 1));
    cek("siapkan dua vertex dan satu edge", addVertex(&graph, 1)
        && addVertex(&graph, 2) && addEdge(&graph, 1, 2));
    first = firstVertex(graph);
    cek("P0 ditolak", !deleteVertex(&graph, 0));
    cek("ID negatif ditolak", !deleteVertex(&graph, -1));
    cek("ID tidak tersedia ditolak", !deleteVertex(&graph, 99));
    cek("vertex dan edge tetap utuh", firstVertex(graph) == first
        && findVertex(graph, 2) != NULL && linksSesuai(graph, 1, harap, 1)
        && backlinksSesuai(graph, 2, sumber, 1));
    clearGraph(&graph);
}

/* Mengecek clearGraph membebaskan vertex beserta edge yang membentuk cycle. */
static void testClearGraphDenganEdge(void) {
    Graph graph;

    printf("== clearGraph dengan edge ==\n");
    createGraph(&graph);
    cek("siapkan tiga vertex", addVertex(&graph, 1) && addVertex(&graph, 2)
        && addVertex(&graph, 10));
    cek("siapkan cycle dan beberapa outgoing edge", addEdge(&graph, 1, 2)
        && addEdge(&graph, 2, 10) && addEdge(&graph, 10, 1) && addEdge(&graph, 1, 10));
    clearGraph(&graph);
    cek("seluruh vertex dan edge dibersihkan", firstVertex(graph) == NULL);
    clearGraph(&graph);
    cek("clear berulang tetap aman", isGraphEmpty(graph));
    cek("graph dapat dipakai kembali", addVertex(&graph, 1) && addVertex(&graph, 2));
    cek("edge lama tidak ikut muncul", !hasEdge(graph, 1, 2) && !hasEdge(graph, 2, 1));
    cek("edge baru dapat ditambahkan", addEdge(&graph, 1, 2));
    clearGraph(&graph);
    cek("graph kembali kosong", isGraphEmpty(graph));
}

/* Menjalankan semua tes dan menampilkan ringkasan hasilnya. */
int main(void) {
    testCreateGraph();
    testIsGraphEmpty();
    testSelectors();
    testFindVertex();
    testAddVertex();
    testAddVertexTolak();
    testClearGraph();
    testHasEdge();
    testAddEdge();
    testAddEdgeTolak();
    testDeleteEdge();
    testDeleteEdgeTolak();
    testDeleteVertex();
    testDeleteVertexTolak();
    testClearGraphDenganEdge();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
