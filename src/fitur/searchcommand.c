#include "fitur/header/searchcommand.h"
#include "fitur/header/searchfitur.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "io/header/input.h"

#include <stdio.h>
#include <stdlib.h>

static void printPages(Page **pages, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("[P%d] %s (parent P%d)\n", getPageId(pages[i]).angka,
               getPageTitle(pages[i]), getParentId(pages[i]).angka);
    }
}

static boolean readChoice(const char *prompt, const char *first, const char *second, boolean *isSecond) {
    char buf[MAX_LEN + 1];

    if (promptWord(prompt, buf) && currentChar == MARK) {
        if (strcompcase(buf, first) == 0) {
            *isSecond = false;
            return true;
        }
        if (strcompcase(buf, second) == 0) {
            *isSecond = true;
            return true;
        }
    }
    printf("Pilihan harus %s atau %s dan diakhiri ';'.\n", first, second);
    return false;
}

boolean commandSearch(Workspace *workspace) {
    char keyword[MAX_LEN + 1];
    Page **pages;
    int count;

    if (!promptText("Masukkan kata pencarian:", keyword) || currentChar != MARK) {
        puts("Kata pencarian tidak boleh kosong dan harus diakhiri ';'.");
        return false;
    }
    pages = searchPages(workspace, keyword, &count);
    if (count == 0) {
        printf("Halaman dengan judul memuat \"%s\" tidak ditemukan.\n", keyword);
    }
    printPages(pages, count);
    free(pages);
    return false;
}

boolean commandPages(Workspace *workspace) {
    boolean byTitle, descending;
    Page **pages;
    int count;

    if (!readChoice("Urutkan berdasarkan (ID/TITLE):", "ID", "TITLE", &byTitle)) return false;
    if (!readChoice("Urutan (ASC/DESC):", "ASC", "DESC", &descending)) return false;

    pages = collectSortedPages(workspace, byTitle ? SORT_BY_TITLE : SORT_BY_ID, descending, &count);
    if (count == 0) {
        puts("Jurnal belum memiliki halaman.");
    }
    printPages(pages, count);
    free(pages);
    return false;
}
