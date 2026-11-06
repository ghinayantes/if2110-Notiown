#include "adt/header/tree/tree.h"
#include <stdio.h>
#include "adt/header/sederhana/string.h"

struct Page {
    const char *title;
};

static int lulus = 0;
static int gagal = 0;

static void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

static boolean anakSesuai(Tree tree, int parentId, int harap[], int n) {
    const TreeNode *parent = findNode(tree, parentId);
    const TreeNode *child;
    int i;

    if (parent == NULL) {
        return false;
    }
    child = parent->firstChild;
    for (i = 0; i < n; i++) {
        if (child == NULL || child->pageId != harap[i] || child->parent != parent) {
            return false;
        }
        child = child->nextSibling;
    }
    return child == NULL;
}

typedef struct {
    int ids[32];
    int levels[32];
    int n;
} Kunjungan;

static void catat(TreeNode *node, int level, void *context) {
    Kunjungan *k = context;

    if (k->n < 32) {
        k->ids[k->n] = node->pageId;
        k->levels[k->n] = level;
    }
    k->n++;
}

static boolean kunjunganSesuai(Kunjungan k, int ids[], int levels[], int n) {
    int i;

    if (k.n != n) {
        return false;
    }
    for (i = 0; i < n; i++) {
        if (k.ids[i] != ids[i] || k.levels[i] != levels[i]) {
            return false;
        }
    }
    return true;
}

typedef struct {
    char buffer[512];
} Tampilan;

static void cetakBaris(TreeNode *node, int level, void *context) {
    Tampilan *t = context;
    char baris[128];
    const char *judul = (node->page != NULL) ? node->page->title : "Workspace";

    snprintf(baris, sizeof baris, "%*s[P%d] %s\n", level * 2, "", node->pageId, judul);
    strncat(t->buffer, baris, sizeof t->buffer - strlen(t->buffer) - 1);
}

static struct Page anomali = {"Jurnal Anomali"};
static struct Page mebel = {"Rencana Mebel"};
static struct Page portal = {"Portal Kampus"};

static boolean siapkanSample(Tree *tree) {
    return createTree(tree)
        && addNode(tree, 0, 1, &anomali)
        && addNode(tree, 0, 2, &mebel)
        && addNode(tree, 1, 3, &portal);
}

static void testCreateTree(void) {
    Tree tree;

    printf("==createTree==\n");
    cek("alokasi root berhasil", createTree(&tree));
    cek("root adalah P0", tree.root != NULL && tree.root->pageId == 0);
    cek("root tanpa parent, anak, sibling, page",
        tree.root->parent == NULL && tree.root->firstChild == NULL
        && tree.root->nextSibling == NULL && tree.root->page == NULL);
    cek("tree baru kosong", isTreeEmpty(tree));
    clearTree(&tree);
}

static void testFindNode(void) {
    Tree tree;

    printf("==findNode==\n");
    cek("siapkan sample", siapkanSample(&tree));
    cek("cari P0 menghasilkan root", findNode(tree, 0) == tree.root);
    cek("cari P1", findNode(tree, 1) != NULL && findNode(tree, 1)->page == &anomali);
    cek("cari P3 (cucu)", findNode(tree, 3) != NULL && findNode(tree, 3)->parent == findNode(tree, 1));
    cek("ID tidak tersedia -> NULL", findNode(tree, 99) == NULL);
    cek("ID negatif -> NULL", findNode(tree, -1) == NULL);
    cek("tree tidak kosong", !isTreeEmpty(tree));
    clearTree(&tree);
    cek("tree NULL root -> findNode NULL", findNode(tree, 0) == NULL);
    cek("tree NULL root dianggap kosong", isTreeEmpty(tree));
}

static void testAddNode(void) {
    Tree tree;
    int urutRoot[] = {1, 2, 5, 10};
    int urutLima[] = {7};

    printf("==addNode==\n");
    createTree(&tree);
    cek("tambah P5 di bawah P0", addNode(&tree, 0, 5, NULL));
    cek("tambah P10 di akhir", addNode(&tree, 0, 10, NULL));
    cek("tambah P1 di awal", addNode(&tree, 0, 1, NULL));
    cek("tambah P2 di tengah", addNode(&tree, 0, 2, NULL));
    cek("anak P0 terurut P1, P2, P5, P10", anakSesuai(tree, 0, urutRoot, 4));
    cek("tambah P7 di bawah P5", addNode(&tree, 5, 7, NULL));
    cek("anak P5 = P7", anakSesuai(tree, 5, urutLima, 1));
    cek("node baru adalah leaf", findNode(tree, 7)->firstChild == NULL);
    findNode(tree, 7)->page = &portal;
    cek("page NULL dapat diisi kemudian", findNode(tree, 7)->page == &portal);

    printf("[addNode]: masukan tidak valid\n");
    cek("P0 ditolak", !addNode(&tree, 0, 0, NULL));
    cek("ID negatif ditolak", !addNode(&tree, 0, -3, NULL));
    cek("duplikat ditolak", !addNode(&tree, 0, 5, NULL));
    cek("duplikat di parent lain ditolak", !addNode(&tree, 1, 7, NULL));
    cek("parent tidak ada ditolak", !addNode(&tree, 99, 20, NULL));
    cek("tree tidak berubah", anakSesuai(tree, 0, urutRoot, 4)&& anakSesuai(tree, 5, urutLima, 1) && subtreeSize(tree, 0) == 5);
    clearTree(&tree);
}

static void testIsInSubtree(void) {
    Tree tree;

    printf("==isInSubtree==\n");
    siapkanSample(&tree);
    cek("P3 di subtree P1", isInSubtree(tree, 1, 3));
    cek("P1 di subtree dirinya", isInSubtree(tree, 1, 1));
    cek("semua di subtree P0", isInSubtree(tree, 0, 1) && isInSubtree(tree, 0, 2) && isInSubtree(tree, 0, 3));
    cek("P2 bukan di subtree P1", !isInSubtree(tree, 1, 2));
    cek("P1 bukan di subtree P3", !isInSubtree(tree, 3, 1));
    cek("ID tidak ada -> false", !isInSubtree(tree, 99, 1) && !isInSubtree(tree, 1, 99));
    clearTree(&tree);
}

static void testMoveNode(void) {
    Tree tree;
    int anakDua[] = {3};
    int anakRoot[] = {1, 2};
    int anakSatuSetelah[] = {2};

    printf("==moveNode==\n");
    siapkanSample(&tree);
    cek("pindah P3 ke P2 (KASUS 1)", moveNode(&tree, 3, 2));
    cek("P3 kini anak P2", anakSesuai(tree, 2, anakDua, 1) && findNode(tree, 3)->parent == findNode(tree, 2));
    cek("P1 tidak lagi punya anak", findNode(tree, 1)->firstChild == NULL);
    cek("page P3 tetap", findNode(tree, 3)->page == &portal);
    cek("parent sama tetap berhasil", moveNode(&tree, 3, 2) && anakSesuai(tree, 2, anakDua, 1));

    printf("[moveNode]: siklus dan tidak valid\n");
    cek("P2 ke P3 (subtree sendiri) ditolak", !moveNode(&tree, 2, 3));
    cek("P2 ke dirinya ditolak", !moveNode(&tree, 2, 2));
    cek("P0 tidak dapat dipindah", !moveNode(&tree, 0, 1));
    cek("halaman tidak ada ditolak", !moveNode(&tree, 99, 0));
    cek("parent tidak ada ditolak", !moveNode(&tree, 3, 99));
    cek("struktur tidak berubah", anakSesuai(tree, 0, anakRoot, 2) && anakSesuai(tree, 2, anakDua, 1));

    printf("[moveNode]: beserta subtree dan urutan\n");
    cek("pindah P2 (beserta P3) ke P1", moveNode(&tree, 2, 1));
    cek("P1 punya anak P2", anakSesuai(tree, 1, anakSatuSetelah, 1));
    cek("P3 ikut pindah", nodeLevel(tree, 3) == 3 && isInSubtree(tree, 1, 3));
    cek("tambah P4 di P0 lalu P2 kembali ke P0 terurut",
        addNode(&tree, 0, 4, NULL) && moveNode(&tree, 2, 0));
    {
        int harap[] = {1, 2, 4};
        cek("anak P0 terurut P1, P2, P4", anakSesuai(tree, 0, harap, 3));
    }
    cek("P1 ke P3 diperbolehkan (P3 bukan subtree P1)", moveNode(&tree, 1, 3));
    cek("kini P3 ke P1 ditolak (P1 di subtree P3)", !moveNode(&tree, 3, 1));
    clearTree(&tree);

    siapkanSample(&tree);
    cek("KASUS 2 spek: P1 ke P3 ditolak", !moveNode(&tree, 1, 3));
    clearTree(&tree);
}

static void testDeleteNode(void) {
    Tree tree;
    int anakRoot[] = {2};

    printf("==deleteNode==\n");
    siapkanSample(&tree);
    cek("P0 tidak dapat dihapus", !deleteNode(&tree, 0));
    cek("ID tidak ada ditolak", !deleteNode(&tree, 99));
    cek("hapus P1 beserta P3 (KASUS 3)", deleteNode(&tree, 1));
    cek("P1 dan P3 hilang", findNode(tree, 1) == NULL && findNode(tree, 3) == NULL);
    cek("P0 hanya punya P2", anakSesuai(tree, 0, anakRoot, 1));
    cek("jumlah halaman 1", subtreeSize(tree, 0) == 1);
    cek("hapus ulang P1 ditolak", !deleteNode(&tree, 1));
    cek("hapus leaf P2", deleteNode(&tree, 2) && isTreeEmpty(tree));
    cek("ID terhapus boleh ditambah lagi", addNode(&tree, 0, 1, NULL));
    clearTree(&tree);
}

static void testStatistik(void) {
    Tree tree;

    printf("==subtreeSize / subtreeDepth / nodeLevel==\n");
    siapkanSample(&tree);
    cek("size P0 = 3 (P0 tidak dihitung)", subtreeSize(tree, 0) == 3);
    cek("size P1 = 2", subtreeSize(tree, 1) == 2);
    cek("size P3 = 1", subtreeSize(tree, 3) == 1);
    cek("size tidak ada = -1", subtreeSize(tree, 99) == -1);
    cek("depth P3 = 0 (KASUS PAGESTATS)", subtreeDepth(tree, 3) == 0);
    cek("depth P1 = 1", subtreeDepth(tree, 1) == 1);
    cek("depth P0 = 2", subtreeDepth(tree, 0) == 2);
    cek("depth tidak ada = -1", subtreeDepth(tree, 99) == -1);
    cek("level P0 = 0, P1 = 1, P3 = 2",nodeLevel(tree, 0) == 0 && nodeLevel(tree, 1) == 1 && nodeLevel(tree, 3) == 2);
    cek("level tidak ada = -1", nodeLevel(tree, 99) == -1);
    clearTree(&tree);
}

static void testTreePath(void) {
    Tree tree;
    int path[8] = {-7, -7, -7, -7, -7, -7, -7, -7};
    int kecil[2] = {-7, -7};

    printf("==treePath==\n");
    siapkanSample(&tree);
    cek("path P3 panjang 3", treePath(tree, 3, path, 8) == 3);
    cek("path P3 = P0 / P1 / P3", path[0] == 0 && path[1] == 1 && path[2] == 3 && path[3] == -7);
    cek("path P0 panjang 1", treePath(tree, 0, path, 8) == 1 && path[0] == 0);
    cek("kapasitas kurang ditolak", treePath(tree, 3, kecil, 2) == -1);
    cek("path tidak diubah saat gagal", kecil[0] == -7 && kecil[1] == -7);
    cek("ID tidak ada ditolak", treePath(tree, 99, path, 8) == -1);
    cek("path NULL ditolak", treePath(tree, 3, NULL, 8) == -1);
    clearTree(&tree);
}

static void testPreorder(void) {
    Tree tree;
    Kunjungan k;
    Tampilan t;
    int idsAll[] = {0, 1, 3, 2};
    int lvAll[] = {0, 1, 2, 1};
    int idsSatu[] = {1, 3};
    int lvSatu[] = {0, 1};
    const char *harap =
        "[P0] Workspace\n"
        "  [P1] Jurnal Anomali\n"
        "    [P3] Portal Kampus\n"
        "  [P2] Rencana Mebel\n";

    printf("==preorderTree==\n");
    siapkanSample(&tree);
    k.n = 0;
    cek("telusuri dari P0", preorderTree(tree, 0, catat, &k));
    cek("urutan P0, P1, P3, P2 dengan level benar", kunjunganSesuai(k, idsAll, lvAll, 4));
    k.n = 0;
    cek("telusuri dari P1", preorderTree(tree, 1, catat, &k));
    cek("urutan P1, P3 level relatif", kunjunganSesuai(k, idsSatu, lvSatu, 2));
    k.n = 0;
    cek("ID tidak ada -> false tanpa kunjungan", !preorderTree(tree, 99, catat, &k) && k.n == 0);
    cek("visitor NULL -> false", !preorderTree(tree, 0, NULL, NULL));

    t.buffer[0] = '\0';
    preorderTree(tree, 0, cetakBaris, &t);
    cek("tampilan TREE P0 sesuai contoh spek", strcmp(t.buffer, harap) == 0);
    printf("%s", t.buffer);
    clearTree(&tree);
}

static void testClearTree(void) {
    Tree tree;
    int i;
    boolean ok = true;

    printf("==clearTree==\n");
    createTree(&tree);
    clearTree(&tree);
    cek("clear tree hanya root", tree.root == NULL);
    clearTree(&tree);
    cek("clear berulang aman", tree.root == NULL);
    cek("dapat dibuat ulang", createTree(&tree));
    for (i = 1; i <= 200 && ok; i++) {
        ok = addNode(&tree, i - 1, i, NULL);
    }
    cek("rantai 200 halaman", ok && subtreeDepth(tree, 0) == 200 && nodeLevel(tree, 200) == 200);
    clearTree(&tree);
    cek("clear tree berisi", tree.root == NULL && isTreeEmpty(tree));
}

int main(void) {
    testCreateTree();
    testFindNode();
    testAddNode();
    testIsInSubtree();
    testMoveNode();
    testDeleteNode();
    testStatistik();
    testTreePath();
    testPreorder();
    testClearTree();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
