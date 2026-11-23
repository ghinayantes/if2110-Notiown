#include "fitur/header/linkfitur.h"
#include "fitur/header/sysInit.h"
#include "fitur/header/blockfitur.h"

#include <stdio.h>

static int lulus = 0;
static int gagal = 0;

/* Opsional: uji kegagalan alokasi dengan -DTEST_LINK_ALLOC -Wl,--wrap=malloc.
   Pembungkus ini hanya dipakai driver, bukan aplikasi. */
#ifdef TEST_LINK_ALLOC
static boolean failNextMalloc = false;
void *__real_malloc(size_t size);

void *__wrap_malloc(size_t size) {
    if (failNextMalloc) {
        failNextMalloc = false;
        return NULL;
    }
    return __real_malloc(size);
}
#endif

static void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

/* Urutan pembuatan sengaja berbeda dari urutan angka ID. */
static boolean setupWorkspace(Workspace *workspace) {
    int ids[] = {10, 2, 1, 3};
    Page page;
    int i;

    if (!workspaceInit(workspace)) {
        cek("inisialisasi workspace", false);
        workspaceDestroy(workspace);
        return false;
    }
    for (i = 0; i < 4; i++) {
        if (!createPage(createID('P', ids[i]), createID('P', 0), "Halaman", &page) ||
            !workspaceAddPage(workspace, page)) {
            cek("menyiapkan halaman", false);
            workspaceDestroy(workspace);
            return false;
        }
    }
    createCounter(1, 11, 1, 1, &workspace->counter);
    return true;
}

static LinkStatus tambah(Workspace *workspace, int sumber, int tujuan) {
    return addLink(workspace, createID('P', sumber), createID('P', tujuan));
}

static LinkStatus hapus(Workspace *workspace, int sumber, int tujuan) {
    return removeLink(workspace, createID('P', sumber), createID('P', tujuan));
}

static int jumlahLink(const Workspace *workspace) {
    const GraphVertex *vertex;
    const GraphEdge *edge;
    int jumlah = 0;

    for (vertex = firstVertex(workspace->links); vertex != NULL; vertex = nextVertex(vertex)) {
        for (edge = firstEdge(vertex); edge != NULL; edge = nextEdge(edge)) jumlah++;
    }
    return jumlah;
}

static boolean urutanLinks(const Workspace *workspace, int sumber, const int harap[], int n) {
    const GraphEdge *edge = firstEdge(findVertex(workspace->links, sumber));
    int i;

    for (i = 0; i < n; i++) {
        if (edge == NULL || edgeTargetId(edge) != harap[i]) return false;
        edge = nextEdge(edge);
    }
    return edge == NULL;
}

static boolean urutanBacklinks(const Workspace *workspace, int tujuan, const int harap[], int n) {
    const GraphVertex *vertex;
    int i = 0;

    for (vertex = firstVertex(workspace->links); vertex != NULL; vertex = nextVertex(vertex)) {
        if (hasEdge(workspace->links, vertexId(vertex), tujuan)) {
            if (i >= n || vertexId(vertex) != harap[i]) return false;
            i++;
        }
    }
    return i == n;
}

static void testTambah(void) {
    Workspace workspace;
    const int keluar[] = {2, 3, 10};
    const int masuk[] = {2, 10};

    puts("== LINK: arah, siklus, dan urutan ==");
    if (!setupWorkspace(&workspace)) return;
    cek("graph awal tanpa link", jumlahLink(&workspace) == 0);
    cek("LINKS awal kosong", urutanLinks(&workspace, 1, NULL, 0));
    cek("BACKLINKS awal kosong", urutanBacklinks(&workspace, 1, NULL, 0));
    cek("tambah P1 -> P10", tambah(&workspace, 1, 10) == LINK_OK);
    cek("arah balik tidak otomatis dibuat", !hasEdge(workspace.links, 10, 1));
    cek("LINK menandai dirty", workspace.dirty);
    cek("tambah target P3", tambah(&workspace, 1, 3) == LINK_OK);
    cek("tambah target P2", tambah(&workspace, 1, 2) == LINK_OK);
    cek("LINKS terurut numerik P2, P3, P10", urutanLinks(&workspace, 1, keluar, 3));
    cek("link dua arah diperbolehkan", tambah(&workspace, 10, 1) == LINK_OK);
    cek("tambah sumber P2", tambah(&workspace, 2, 1) == LINK_OK);
    cek("BACKLINKS terurut numerik P2, P10", urutanBacklinks(&workspace, 1, masuk, 2));
    cek("siklus tiga halaman diperbolehkan", tambah(&workspace, 2, 3) == LINK_OK
        && tambah(&workspace, 3, 1) == LINK_OK);
    cek("seluruh edge siklus tetap ada", hasEdge(workspace.links, 1, 2)
        && hasEdge(workspace.links, 2, 3) && hasEdge(workspace.links, 3, 1));
    cek("query tidak menghapus link", jumlahLink(&workspace) == 7);
    cek("counter ID tidak berubah", getNextPage(&workspace.counter) == 11
        && getNextBlock(&workspace.counter) == 1 && getNextTag(&workspace.counter) == 1);
    workspaceDestroy(&workspace);
}

static void testTolak(void) {
    Workspace workspace;
    ID sumber[] = {
        {'P', 0}, {'P', 99}, {'P', -1}, {'B', 1},
        {'P', 1}, {'P', 1}, {'P', 1}, {'P', 1}, {'P', 1}
    };
    ID tujuan[] = {
        {'P', 1}, {'P', 1}, {'P', 1}, {'P', 2},
        {'P', 0}, {'P', 99}, {'P', -1}, {'T', 2}, {'P', 1}
    };
    LinkStatus harap[] = {
        LINK_SOURCE_NOT_FOUND, LINK_SOURCE_NOT_FOUND, LINK_SOURCE_NOT_FOUND, LINK_SOURCE_NOT_FOUND,
        LINK_TARGET_NOT_FOUND, LINK_TARGET_NOT_FOUND, LINK_TARGET_NOT_FOUND, LINK_TARGET_NOT_FOUND,
        LINK_SELF
    };
    int i;

    puts("== LINK/UNLINK: input invalid tidak mengubah data ==");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan satu link", tambah(&workspace, 1, 2) == LINK_OK);
    workspace.dirty = false;
    for (i = 0; i < 9; i++) {
        cek("LINK menolak endpoint invalid/self", addLink(&workspace, sumber[i], tujuan[i]) == harap[i]);
        cek("UNLINK menolak endpoint invalid/self", removeLink(&workspace, sumber[i], tujuan[i]) == harap[i]);
        cek("edge dan dirty tetap setelah penolakan", jumlahLink(&workspace) == 1
            && hasEdge(workspace.links, 1, 2) && !workspace.dirty);
    }
    cek("link duplikat ditolak", tambah(&workspace, 1, 2) == LINK_EXISTS);
    cek("link yang tidak ada tidak dapat dihapus", hapus(&workspace, 2, 1) == LINK_NOT_FOUND);
    cek("penolakan tidak mengubah counter/dirty", getNextPage(&workspace.counter) == 11
        && getNextBlock(&workspace.counter) == 1 && getNextTag(&workspace.counter) == 1
        && !workspace.dirty && jumlahLink(&workspace) == 1);
    workspace.dirty = true;
    cek("penolakan tidak mereset dirty yang sudah true",
        tambah(&workspace, 1, 2) == LINK_EXISTS && workspace.dirty);
    workspaceDestroy(&workspace);
}

static void testHapus(void) {
    Workspace workspace;
    const int sisa[] = {3, 10};

    puts("== UNLINK ==");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan outgoing dan arah balik", tambah(&workspace, 1, 2) == LINK_OK
        && tambah(&workspace, 1, 3) == LINK_OK && tambah(&workspace, 1, 10) == LINK_OK
        && tambah(&workspace, 2, 1) == LINK_OK);
    workspace.dirty = false;
    cek("hapus edge awal", hapus(&workspace, 1, 2) == LINK_OK);
    cek("UNLINK menandai dirty", workspace.dirty);
    cek("arah balik tetap ada", hasEdge(workspace.links, 2, 1));
    cek("link lain tetap terurut", urutanLinks(&workspace, 1, sisa, 2));
    cek("hapus edge akhir", hapus(&workspace, 1, 10) == LINK_OK);
    cek("hapus edge terakhir milik P1", hapus(&workspace, 1, 3) == LINK_OK);
    cek("LINKS P1 kosong", urutanLinks(&workspace, 1, NULL, 0));
    cek("hapus arah balik", hapus(&workspace, 2, 1) == LINK_OK);
    cek("graph masih punya seluruh vertex", findVertex(workspace.links, 1) != NULL
        && findVertex(workspace.links, 2) != NULL && findVertex(workspace.links, 3) != NULL
        && findVertex(workspace.links, 10) != NULL && jumlahLink(&workspace) == 0);
    cek("link boleh ditambahkan kembali setelah UNLINK", tambah(&workspace, 1, 2) == LINK_OK);
    cek("counter tidak berubah", getNextPage(&workspace.counter) == 11
        && getNextBlock(&workspace.counter) == 1 && getNextTag(&workspace.counter) == 1);
    workspaceDestroy(&workspace);
}

static void testKosong(void) {
    Workspace workspace;

    puts("== Jurnal kosong ==");
    if (!workspaceInit(&workspace)) {
        cek("inisialisasi jurnal kosong", false);
        workspaceDestroy(&workspace);
        return;
    }
    cek("LINK pada jurnal kosong ditolak", tambah(&workspace, 1, 2) == LINK_SOURCE_NOT_FOUND);
    cek("UNLINK pada jurnal kosong ditolak", hapus(&workspace, 1, 2) == LINK_SOURCE_NOT_FOUND);
    cek("P0 bukan halaman link", tambah(&workspace, 0, 0) == LINK_SOURCE_NOT_FOUND);
    cek("tidak membuat vertex atau menandai dirty", isGraphEmpty(workspace.links) && !workspace.dirty);
    cek("counter awal tetap", getNextPage(&workspace.counter) == 1
        && getNextBlock(&workspace.counter) == 1 && getNextTag(&workspace.counter) == 1);
    workspaceDestroy(&workspace);
}

/* Contoh spesifikasi serta hubungan link yang berbeda dari hubungan parent. */
static void testHasilLoad(void) {
    Workspace workspace;
    const Page *page1, *page2, *page3;
    const Block *block;
    const int tujuan[] = {2};
    const int sumber[] = {1};
    int i;

    puts("== F06: data hasil load dan data selain link ==");
    if (!workspaceInit(&workspace)) {
        cek("inisialisasi untuk load", false);
        workspaceDestroy(&workspace);
        return;
    }
    if (!loadWorkspaceFromFolder("sample-data/jurnal", &workspace)) {
        cek("memuat sample jurnal", false);
        workspaceDestroy(&workspace);
        return;
    }
    cek("hasil load bersih", !workspace.dirty);
    cek("dua link sample tersedia", jumlahLink(&workspace) == 2
        && hasEdge(workspace.links, 2, 3) && hasEdge(workspace.links, 3, 1));
    cek("LINKS sample P1 kosong", urutanLinks(&workspace, 1, NULL, 0));
    cek("tambah P1 -> P2 sesuai contoh F06", tambah(&workspace, 1, 2) == LINK_OK);
    cek("LINKS P1 menunjuk P2", urutanLinks(&workspace, 1, tujuan, 1));
    cek("BACKLINKS P2 berasal dari P1", urutanBacklinks(&workspace, 2, sumber, 1));
    cek("siklus P1 -> P2 -> P3 -> P1 diperbolehkan", jumlahLink(&workspace) == 3);
    cek("hapus link sample P2 -> P3", hapus(&workspace, 2, 3) == LINK_OK);
    cek("LINKS P2 menjadi kosong", urutanLinks(&workspace, 2, NULL, 0));
    cek("BACKLINKS P3 menjadi kosong", urutanBacklinks(&workspace, 3, NULL, 0));
    cek("link lain tidak terhapus", hasEdge(workspace.links, 1, 2)
        && hasEdge(workspace.links, 3, 1) && jumlahLink(&workspace) == 2);
    page1 = findNode(workspace.pages, 1)->page;
    page2 = findNode(workspace.pages, 2)->page;
    page3 = findNode(workspace.pages, 3)->page;
    cek("parent P1/P2 tetap P0 dan parent P3 tetap P1", getParentId(page1).angka == 0
        && getParentId(page2).angka == 0 && getParentId(page3).angka == 1);
    cek("judul halaman tidak berubah", strequal(getPageTitle(page1), "Jurnal Anomali")
        && strequal(getPageTitle(page2), "Rencana Mebel")
        && strequal(getPageTitle(page3), "Portal Kampus"));
    cek("blok TEXT tidak berubah", (block = findBlockById(&workspace, createID('B', 1))) != NULL
        && !isCheckBlock(block) && strequal(getBlockText(block), "Portal ditemukan.")
        && getBlockPosition(&workspace, createID('B', 1)) == 1);
    cek("checklist DONE tetap", (block = findBlockById(&workspace, createID('B', 2))) != NULL
        && isCheckBlock(block) && isBlockChecked(block)
        && strequal(getBlockText(block), "Periksa koordinat")
        && getBlockPosition(&workspace, createID('B', 2)) == 1);
    cek("checklist TODO tetap", (block = findBlockById(&workspace, createID('B', 3))) != NULL
        && isCheckBlock(block) && !isBlockChecked(block)
        && strequal(getBlockText(block), "Bawa senter")
        && getBlockPosition(&workspace, createID('B', 3)) == 2);
    cek("tag dan relasinya tidak berubah", tagCount(&workspace.tags) == 2
        && countPagesOfTag(&workspace.tags, createID('T', 1)) == 2
        && countPagesOfTag(&workspace.tags, createID('T', 2)) == 1
        && hasRelation(&workspace.tags.relations, createID('P', 1), createID('T', 1))
        && hasRelation(&workspace.tags.relations, createID('P', 3), createID('T', 1))
        && hasRelation(&workspace.tags.relations, createID('P', 2), createID('T', 2)));
    cek("seluruh counter sample tidak berubah", getNextPage(&workspace.counter) == 4
        && getNextBlock(&workspace.counter) == 4 && getNextTag(&workspace.counter) == 3);
    workspace.dirty = false;
    cek("duplikat hasil load ditolak", tambah(&workspace, 3, 1) == LINK_EXISTS);
    cek("UNLINK berulang ditolak", hapus(&workspace, 2, 3) == LINK_NOT_FOUND);
    cek("penolakan setelah load tidak mengubah dirty", !workspace.dirty);
    for (i = 0; i < 1000; i++) {
        if (tambah(&workspace, 2, 3) != LINK_OK || hapus(&workspace, 2, 3) != LINK_OK) break;
    }
    cek("1000 siklus LINK/UNLINK tetap konsisten", i == 1000 && jumlahLink(&workspace) == 2);
    workspaceDestroy(&workspace);
}

#ifdef TEST_LINK_ALLOC
static void testAlokasiGagal(void) {
    Workspace workspace;

    puts("== LINK: kegagalan alokasi ==");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan link lain", tambah(&workspace, 1, 3) == LINK_OK);
    workspace.dirty = false;
    failNextMalloc = true;
    cek("alokasi edge gagal dilaporkan", tambah(&workspace, 1, 2) == LINK_ALLOC_FAILED);
    cek("gagal alokasi tidak mengubah graph", !hasEdge(workspace.links, 1, 2)
        && hasEdge(workspace.links, 1, 3) && jumlahLink(&workspace) == 1);
    cek("gagal alokasi tidak mengubah dirty/counter", !workspace.dirty
        && getNextPage(&workspace.counter) == 11 && getNextBlock(&workspace.counter) == 1
        && getNextTag(&workspace.counter) == 1);
    cek("LINK dapat dicoba kembali", tambah(&workspace, 1, 2) == LINK_OK);
    workspace.dirty = false;
    failNextMalloc = true;
    cek("duplikat ditolak sebelum alokasi", tambah(&workspace, 1, 2) == LINK_EXISTS && failNextMalloc);
    failNextMalloc = false;
    workspaceDestroy(&workspace);
}
#endif

int main(void) {
    testTambah();
    testTolak();
    testHapus();
    testKosong();
    testHasilLoad();
#ifdef TEST_LINK_ALLOC
    testAlokasiGagal();
#endif
    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
