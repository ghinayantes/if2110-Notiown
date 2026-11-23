#include "fitur/header/pagemovecommand.h"
#include "fitur/header/pagemovefitur.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "io/header/input.h"

#include <stdio.h>

static boolean readPageId(const char *prompt, ID *pageId) {
    char buf[MAX_LEN + 1];

    if (!promptWord(prompt, buf) || currentChar != MARK || !parseIDPrefix(buf, 'P', pageId)) {
        puts("ID halaman tidak valid (contoh: P1) dan harus diakhiri ';'.");
        return false;
    }
    return true;
}

boolean commandPageMove(Workspace *workspace) {
    ID pageId, parentId;

    if (!readPageId("Masukkan ID halaman:", &pageId)) return false;
    if (!readPageId("Masukkan ID parent baru:", &parentId)) return false;

    switch (movePage(workspace, pageId, parentId)) {
        case PAGEOP_OK:
            printf("P%d berhasil dipindahkan ke P%d.\n", pageId.angka, parentId.angka);
            return true;
        case PAGEOP_IS_ROOT: puts("Pemindahan gagal: P0 (Workspace) tidak dapat dipindahkan."); break;
        case PAGEOP_NOT_FOUND: printf("Pemindahan gagal: halaman P%d tidak ditemukan.\n", pageId.angka); break;
        case PAGEOP_PARENT_NOT_FOUND: printf("Pemindahan gagal: parent P%d tidak ditemukan.\n", parentId.angka); break;
        case PAGEOP_MOVE_TO_SELF: puts("Pemindahan gagal: halaman tidak dapat dipindahkan ke dirinya sendiri."); break;
        case PAGEOP_MOVE_INTO_SUBTREE:
            printf("Pemindahan gagal: P%d berada di dalam subtree P%d.\n", parentId.angka, pageId.angka);
            break;
        case PAGEOP_SAME_PARENT: printf("P%d sudah berada di bawah P%d.\n", pageId.angka, parentId.angka); break;
        default: puts("Pemindahan gagal."); break;
    }
    return false;
}



boolean commandPageDelete(Workspace *workspace) {
    ID pageId;
    int pages, blocks;
    char question[128];

    if (!readPageId("Masukkan ID halaman:", &pageId)) return false;
    if (isP0(pageId)) {
        puts("Penghapusan gagal: P0 (Workspace) tidak dapat dihapus.");
        return false;
    }
    countPageSubtree(workspace, pageId, &pages, &blocks);
    if (pages == 0) {
        printf("Penghapusan gagal: halaman P%d tidak ditemukan.\n", pageId.angka);
        return false;
    }

    snprintf(question, sizeof question, "Hapus P%d dan subhalamannya: %d halaman, %d blok? (Y/N)",
             pageId.angka, pages, blocks);
    if (!promptConfirm(question)) {
        puts("Penghapusan dibatalkan.");
        return false;
    }
    if (deletePage(workspace, pageId) != PAGEOP_OK) {
        puts("Penghapusan gagal.");
        return false;
    }
    printf("%d halaman dan %d blok berhasil dihapus.\n", pages, blocks);
    return true;
}
