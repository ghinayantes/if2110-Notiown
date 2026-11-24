#include "fitur/header/searchfitur.h"

#include <stdlib.h>

static int comparePages(const Page *a, const Page *b, PageSortKey key, boolean descending) {
    int idA = getPageId(a).angka;
    int idB = getPageId(b).angka;
    int cmp;

    if (key == SORT_BY_TITLE) {
        cmp = strcompcase(getPageTitle(a), getPageTitle(b));
        if (descending) cmp = -cmp;
        if (cmp != 0) return cmp;
        return idA - idB;
    }
    return descending ? idB - idA : idA - idB;
}

static void sortPages(Page **pages, int count, PageSortKey key, boolean descending) {
    int i, j;
    Page *current;

    for (i = 1; i < count; i++) {
        current = pages[i];
        j = i - 1;
        while (j >= 0 && comparePages(pages[j], current, key, descending) > 0) {
            pages[j + 1] = pages[j];
            j--;
        }
        pages[j + 1] = current;
    }
}

static Page **collectPages(const Workspace *workspace, const char *keyword, int *count) {
    PageEntry *entry;
    Page **pages;
    int total = 0;

    *count = 0;
    for (entry = workspace->pageStorage; entry != NULL; entry = entry->next) total++;
    if (total == 0) return NULL;

    pages = malloc((size_t)total * sizeof *pages);
    if (pages == NULL) return NULL;

    for (entry = workspace->pageStorage; entry != NULL; entry = entry->next) {
        if (keyword == NULL || strcontainscase(getPageTitle(&entry->data), keyword)) {
            pages[(*count)++] = &entry->data;
        }
    }
    if (*count == 0) {
        free(pages);
        return NULL;
    }
    return pages;
}

Page **collectSortedPages(const Workspace *workspace, PageSortKey key, boolean descending, int *count) {
    Page **pages = collectPages(workspace, NULL, count);

    if (pages != NULL) sortPages(pages, *count, key, descending);
    return pages;
}

Page **searchPages(const Workspace *workspace, const char *keyword, int *count) {
    Page **pages = collectPages(workspace, keyword, count);

    if (pages != NULL) sortPages(pages, *count, SORT_BY_ID, false);
    return pages;
}
