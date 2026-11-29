#include "fitur/header/linkpathcommand.h"
#include "fitur/header/linkpathfitur.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "io/header/input.h"

#include <stdio.h>
#include <stdlib.h>

static boolean readPageId(const Workspace *workspace, const char *prompt, ID *pageId) {
    char buf[MAX_LEN + 1];

    if (!promptWord(prompt, buf) || currentChar != MARK) {
        puts("ID halaman harus berupa satu kata, misalnya P1, dan diakhiri ';'.");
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

boolean commandLinkPath(Workspace *workspace) {
    ID sourceId, targetId;
    int *path;
    int count, i;

    if (!readPageId(workspace, "Masukkan ID halaman sumber:", &sourceId) ||
        !readPageId(workspace, "Masukkan ID halaman tujuan:", &targetId)) return false;

    switch (findLinkPath(workspace, sourceId, targetId, &path, &count)) {
        case LINKPATH_OK:
            break;
        case LINKPATH_NOT_FOUND:
            printf("Tidak ada jalur link dari P%d ke P%d.\n", sourceId.angka, targetId.angka);
            return false;
        default:
            puts("Pencarian jalur gagal: memori tidak cukup.");
            return false;
    }
    for (i = 0; i < count; i++) {
        printf("%sP%d %s", i == 0 ? "" : " -> ", path[i],
               getPageTitleById(&workspace->pages, createID('P', path[i])));
    }
    printf("\nPanjang: %d link\n", count - 1);
    free(path);
    return false;
}
