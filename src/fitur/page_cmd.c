#include "fitur/page_cmd.h"

#include <stdio.h>
#include <stdlib.h>

#include "io/input.h"
#include "adt/header/sederhana/block.h"
#include "adt/header/sederhana/string.h"

#define ID_STR_LEN 16
#define RAW_INPUT_LEN 32

/* helper*/

static void prompt(const char *text) {
    printf("%s", text);
    fflush(stdout);
}

boolean promptPageId(const char *text, const char *failPrefix,
                            const char *what, ID *id) {
    char raw[RAW_INPUT_LEN];
    InputStatus status;

    prompt(text);
    status = readPageId(id, raw, RAW_INPUT_LEN);
    switch (status) {
    case INPUT_OK:
        return true;
    case INPUT_EMPTY:
        printf("%s: ID %s tidak boleh kosong.\n", failPrefix, what);
        break;
    case INPUT_EXTRA:
        printf("%s: masukkan tepat satu ID %s.\n", failPrefix, what);
        break;
    case INPUT_INVALID:
        printf("%s: \"%s\" bukan ID halaman yang valid (contoh: P1).\n", failPrefix, raw);
        break;
    case INPUT_TOO_LONG:
        printf("%s: ID %s tidak valid (contoh: P1).\n", failPrefix, what);
        break;
    case INPUT_EOF:
        printf("\n");
        break;
    }
    return false;
}

boolean promptTitle(const char *text, const char *failPrefix, char *buf) {
    InputStatus status;

    prompt(text);
    status = readText(buf, MAX_LEN);
    switch (status) {
    case INPUT_OK:
        if (!isTitleValid(buf)) {
            printf("%s: judul hanya boleh terdiri dari satu baris.\n", failPrefix);
            return false;
        }
        return true;
    case INPUT_EMPTY:
        printf("%s: judul tidak boleh kosong.\n", failPrefix);
        break;
    case INPUT_TOO_LONG:
        printf("%s: judul maksimal %d karakter.\n", failPrefix, MAX_LEN);
        break;
    case INPUT_EOF:
        printf("\n");
        break;
    default:
        printf("%s: judul tidak valid.\n", failPrefix);
        break;
    }
    return false;
}

void idStr(ID id, char *buf) {
    if (!IDtoString(id, buf, ID_STR_LEN)) {
        buf[0] = '\0';
    }
}

/* PAGEADD */

void cmdPageAdd(Journal *j) {
    const char *fail = "Halaman tidak dapat dibuat";
    char title[MAX_LEN + 1];
    char buf[ID_STR_LEN];
    ID parentId;
    ID newId;

    if (!promptPageId("Masukkan ID parent: ", fail, "parent", &parentId)) {
        return;
    }
    if (!journalIsValidParent(j, parentId)) {
        idStr(parentId, buf);
        printf("%s: parent %s tidak ditemukan.\n", fail, buf);
        return;
    }
    if (!promptTitle("Masukkan judul halaman: ", fail, title)) {
        return;
    }

    switch (journalAddPage(j, parentId, title, &newId)) {
    case JOURNAL_OK:
        idStr(newId, buf);
        printf("Halaman %s berhasil dibuat.\n", buf);
        break;
    case JOURNAL_PARENT_NOT_FOUND:
        idStr(parentId, buf);
        printf("%s: parent %s tidak ditemukan.\n", fail, buf);
        break;
    case JOURNAL_INVALID_TITLE:
        printf("%s: judul tidak valid.\n", fail);
        break;
    case JOURNAL_ID_EXHAUSTED:
    case JOURNAL_ID_TAKEN:
        printf("%s: ID halaman baru tidak tersedia.\n", fail);
        break;
    case JOURNAL_NO_MEMORY:
        printf("%s: memori tidak cukup.\n", fail);
        break;
    }
}

/*PAGETITLE */

void cmdPageTitle(Journal *j) {
    const char *fail = "Judul tidak dapat diubah";
    char title[MAX_LEN + 1];
    char buf[ID_STR_LEN];
    ID pageId;
    Page *page;

    if (!promptPageId("Masukkan ID halaman: ", fail, "halaman", &pageId)) {
        return;
    }
    if (isP0(pageId)) {
        printf("%s: P0 (Workspace) tidak dapat diubah.\n", fail);
        return;
    }
    page = journalFindPage(j, pageId);
    if (page == NULL) {
        idStr(pageId, buf);
        printf("%s: halaman %s tidak ditemukan.\n", fail, buf);
        return;
    }
    if (!promptTitle("Masukkan judul baru: ", fail, title)) {
        return;
    }

    idStr(pageId, buf);
    if (strequal(getPageTitle(page), title)) {
        printf("Judul halaman %s sudah \"%s\"; tidak ada perubahan.\n", buf, title);
        return;
    }
    if (!setPageTitle(page, title)) {
        printf("%s: judul tidak valid.\n", fail);
        return;
    }
    j->dirty = true;
    printf("Judul halaman %s berhasil diubah.\n", buf);
}

/* PAGEVIEW */

static const char *titleOfNode(const TreeNode *node) {
    return (node->page == NULL) ? "Workspace" : getPageTitle(node->page);
}

void printLocation(const Journal *j, int pageNum) {
    int capacity = nodeLevel(j->pages, pageNum) + 1;
    int *path;
    int length;
    int i;

    if (capacity < 1) {
        printf("(tidak diketahui)");
        return;
    }
    path = malloc((size_t)capacity * sizeof *path);
    if (path == NULL) {
        printf("(tidak diketahui)");
        return;
    }
    length = treePath(j->pages, pageNum, path, capacity);
    for (i = 0; i < length; i++) {
        if (i > 0) {
            printf(" / ");
        }
        printf("%s", titleOfNode(findNode(j->pages, path[i])));
    }
    free(path);
}


int compareTagView(const Journal *j, ID a, ID b) {
    const char *nameA = journalTagName(j, a);
    const char *nameB = journalTagName(j, b);
    int cmp;

    if (nameA != NULL && nameB != NULL) {
        cmp = strcomp(nameA, nameB);
        if (cmp != 0) {
            return cmp;
        }
    }
    return compareID(a, b);
}


void printTags(const Journal *j, ID pageId) {
    const MultilistPage *header = findPageHeader(&j->pageTags, pageId);
    const MultilistRelation *rel;
    ID last = createID('T', 0);
    ID best = createID('T', 0);
    boolean hasLast = false;
    boolean found;
    boolean first = true;
    const char *name;
    char buf[ID_STR_LEN];

    do {
        found = false;
        rel = (header == NULL) ? NULL : getFirstRelationOfPage(header);
        while (rel != NULL) {
            ID tagId = getRelationTagId(rel);
            if ((!hasLast || compareTagView(j, tagId, last) > 0)
                && (!found || compareTagView(j, tagId, best) < 0)) {
                best = tagId;
                found = true;
            }
            rel = getNextRelationInPage(rel);
        }
        if (found) {
            name = journalTagName(j, best);
            if (name == NULL) {
                idStr(best, buf);
                name = buf;
            }
            printf("%s%s", first ? "" : ", ", name);
            first = false;
            last = best;
            hasLast = true;
        }
    } while (found);

    if (first) {
        printf("(kosong)");
    }
}

void printBlocks(Page *page) {
    const LinkedListNode *node = getPageBlocks(page)->first;
    const Block *block;
    char buf[ID_STR_LEN];
    int pos = 1;

    if (node == NULL) {
        printf("Blok: (kosong)\n");
        return;
    }
    printf("Blok:\n");
    while (node != NULL) {
        block = node->block;
        idStr(getBlockId(block), buf);
        if (isCheckBlock(block)) {
            printf("  %d. [%s] CHECK [%c] %s\n", pos, buf,
                   isBlockChecked(block) ? 'x' : ' ', getBlockText(block));
        } else {
            printf("  %d. [%s] TEXT %s\n", pos, buf, getBlockText(block));
        }
        node = node->next;
        pos++;
    }
}

void printSubpages(const TreeNode *node) {
    const TreeNode *child = node->firstChild;
    char buf[ID_STR_LEN];

    if (child == NULL) {
        printf("Subhalaman: (kosong)\n");
        return;
    }
    printf("Subhalaman:\n");
    while (child != NULL) {
        idStr(getPageId(child->page), buf);
        printf("  [%s] %s\n", buf, getPageTitle(child->page));
        child = child->nextSibling;
    }
}

void cmdPageView(const Journal *j) {
    char buf[ID_STR_LEN];
    char parentBuf[ID_STR_LEN];
    ID pageId;
    TreeNode *node;
    Page *page;

    if (!promptPageId("Masukkan ID halaman: ", "Halaman tidak dapat ditampilkan",
                      "halaman", &pageId)) {
        return;
    }
    if (isP0(pageId)) {
        printf(" Gunakan tree dengan P0 untuk melihat seluruh jurnal\n");
        return;
    }
    node = findNode(j->pages, pageId.angka);
    if (node == NULL || node->page == NULL) {
        idStr(pageId, buf);
        printf("Halaman tidak dapat ditampilkan: halaman %s tidak ditemukan.\n", buf);
        return;
    }
    page = node->page;

    idStr(getPageId(page), buf);
    idStr(getParentId(page), parentBuf);
    printf("[%s] %s\n", buf, getPageTitle(page));
    printf("Parent: %s\n", parentBuf);
    printf("Lokasi: ");
    printLocation(j, pageId.angka);
    printf("\nTag: ");
    printTags(j, pageId);
    printf("\n");
    printBlocks(page);
    printSubpages(node);
}
