#include "fitur/header/linkcommand.h"
#include "fitur/header/linkfitur.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "io/header/input.h"

#include <stdio.h>

static boolean readPageId(const Workspace *workspace, const char *prompt, ID *pageId) {
    char buf[MAX_LEN + 1];

    if (!promptWord(prompt, buf)) {
        puts("ID halaman harus berupa satu kata, misalnya P1, dan diakhiri ';'.");
        return false;
    }
    if (currentChar != MARK) {
        puts("Input harus diakhiri ';'.");
        return false;
    }
    if (!parseIDPrefix(buf, 'P', pageId) || pageId->angka < 1) {
        puts("ID halaman tidak valid; gunakan P1 dan seterusnya, bukan P0.");
        return false;
    }
    if (!isPageAvailable(&workspace->pages, *pageId)) {
        printf("Halaman P%d tidak ditemukan.\n", pageId->angka);
        return false;
    }
    return true;
}

static boolean reportStatus(LinkStatus status) {
    switch (status) {
        case LINK_OK: return true;
        case LINK_SOURCE_NOT_FOUND: puts("Halaman sumber tidak ditemukan."); break;
        case LINK_TARGET_NOT_FOUND: puts("Halaman tujuan tidak ditemukan."); break;
        case LINK_SELF: puts("Halaman tidak dapat menautkan dirinya sendiri."); break;
        case LINK_EXISTS: puts("Link sudah ada; pasangan yang sama tidak boleh ditambahkan dua kali."); break;
        case LINK_NOT_FOUND: puts("Link tidak ditemukan."); break;
        default: puts("Link gagal ditambahkan: memori tidak cukup."); break;
    }
    return false;
}

boolean commandLink(Workspace *workspace) {
    ID sourceId, targetId;

    if (!readPageId(workspace, "Masukkan ID halaman sumber:", &sourceId) ||
        !readPageId(workspace, "Masukkan ID halaman tujuan:", &targetId)) return false;
    if (!reportStatus(addLink(workspace, sourceId, targetId))) return false;
    puts("Link berhasil ditambahkan.");
    return true;
}

boolean commandUnlink(Workspace *workspace) {
    ID sourceId, targetId;

    if (!readPageId(workspace, "Masukkan ID halaman sumber:", &sourceId) ||
        !readPageId(workspace, "Masukkan ID halaman tujuan:", &targetId)) return false;
    if (!reportStatus(removeLink(workspace, sourceId, targetId))) return false;
    puts("Link berhasil dihapus.");
    return true;
}

static void printLinkedPage(const Workspace *workspace, int pageId) {
    printf("[P%d] %s\n", pageId, getPageTitleById(&workspace->pages, createID('P', pageId)));
}

boolean commandLinks(Workspace *workspace) {
    ID pageId;
    const GraphEdge *edge;

    if (!readPageId(workspace, "Masukkan ID halaman:", &pageId)) return false;
    /* Edge graph sudah terurut menurut angka ID target, bukan judul. */
    edge = firstEdge(findVertex(workspace->links, pageId.angka));
    if (edge == NULL) puts("Belum ada halaman yang dirujuk.");
    for (; edge != NULL; edge = nextEdge(edge)) {
        printLinkedPage(workspace, edgeTargetId(edge));
    }
    return false;
}

boolean commandBacklinks(Workspace *workspace) {
    ID pageId;
    const GraphVertex *vertex;
    boolean any = false;

    if (!readPageId(workspace, "Masukkan ID halaman:", &pageId)) return false;
    /* Vertex graph terurut numerik; hanya sumber yang menuju pageId ditampilkan. */
    for (vertex = firstVertex(workspace->links); vertex != NULL; vertex = nextVertex(vertex)) {
        if (hasEdge(workspace->links, vertexId(vertex), pageId.angka)) {
            printLinkedPage(workspace, vertexId(vertex));
            any = true;
        }
    }
    if (!any) puts("Belum ada halaman yang merujuk.");
    return false;
}
