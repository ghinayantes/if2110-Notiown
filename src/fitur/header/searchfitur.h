#ifndef SEARCHFITUR_H
#define SEARCHFITUR_H

#include "fitur/header/workspace.h"

typedef enum {
    SORT_BY_ID,
    SORT_BY_TITLE
} PageSortKey;

/* PAGES: sorting array hingga terurut dgn catatan pemanggil wajib free, NULL jika kosong */
Page **collectSortedPages(const Workspace *workspace, PageSortKey key, boolean descending, int *count);

/* SEARCH: halaman yang judulnya memuat keyword (abaikan kapital) */
Page **searchPages(const Workspace *workspace, const char *keyword, int *count);

#endif
