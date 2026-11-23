#include "fitur/header/linkfitur.h"
#include "fitur/header/sysInit.h"

#include <stdio.h>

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

int main(void) {
    testTambah();
    testTolak();
    testHapus();
    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
