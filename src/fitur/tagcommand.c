#include "fitur/header/tagcommand.h"
#include "adt/header/sederhana/string.h"
#include "io/header/input.h"

#include <stdio.h>

static boolean readPageId(const Tree *pages, ID *pageId) {
    char buf[MAX_LEN + 1];
    if (!promptWord("Masukkan ID halaman:", buf) || !parseIDPrefix(buf, 'P', pageId) ||
        pageId->angka < 1) {
        printf("ID halaman tidak valid.\n");
        return false;
    }
    if (!isPageAvailable(pages, *pageId)) {
        printf("Halaman %s tidak ditemukan.\n", buf);
        return false;
    }
    return true;
}

static boolean readTagId(const TagState *s, ID *tagId) {
    char buf[MAX_LEN + 1];
    if (!promptWord("Masukkan ID tag:", buf) || !parseIDPrefix(buf, 'T', tagId) ||
        tagId->angka < 1) {
        printf("ID tag tidak valid.\n");
        return false;
    }
    if (findTagById(s, *tagId) == NULL) {
        printf("Tag %s tidak ditemukan.\n", buf);
        return false;
    }
    return true;
}

static void printTag(const Tag *t) {
    printf("[");
    printID(getTagId(t));
    printf("] %s", getTagName(t));
}

static void printPage(const Tree *pages, ID pageId) {
    const char *title = getPageTitleById(pages, pageId);
    printf("[");
    printID(pageId);
    printf("] %s\n", (title == NULL) ? "" : title);
}

boolean commandTagAdd(TagState *s, IDCounter *counter) {
    char name[MAX_LEN + 1];
    ID tagId;
    if (!promptWord("Masukkan nama tag:", name)) {
        printf("Nama tag harus berupa satu kata.\n");
        return false;
    }
    switch (addTag(s, counter, name, &tagId)) {
    case TAG_OK:
        printf("Tag ");
        printID(tagId);
        printf(" berhasil dibuat.\n");
        return true;
    case TAG_NAME_INVALID:
        printf("Nama tag hanya boleh berisi huruf kecil, angka, '_', atau '-'.\n");
        return false;
    case TAG_NAME_EXISTS:
        printf("Tag %s sudah ada.\n", name);
        return false;
    case TAG_COUNTER_FULL:
        printf("ID tag sudah habis.\n");
        return false;
    default:
        printf("Tag gagal dibuat: memori tidak cukup.\n");
        return false;
    }
}

boolean commandTagDelete(TagState *s) {
    char question[MAX_LEN + 64];
    ID tagId;
    if (!readTagId(s, &tagId)) return false;
    sprintf(question, "Hapus tag %s dari katalog dan seluruh halaman? (Y/N)",
            getTagName(findTagById(s, tagId)));
    if (!promptConfirm(question)) {
        printf("Penghapusan dibatalkan.\n");
        return false;
    }
    deleteTag(s, tagId);
    printf("Tag berhasil dihapus.\n");
    return true;
}

void commandTagList(const TagState *s) {
    int i;
    if (tagCount(s) == 0) {
        printf("Belum ada tag.\n");
        return;
    }
    for (i = 0; i < tagCount(s); i++) {
        const Tag *t = getTagAt(s, i);
        printTag(t);
        printf(" - %d halaman\n", countPagesOfTag(s, getTagId(t)));
    }
}

boolean commandTag(TagState *s, const Tree *pages) {
    ID pageId;
    ID tagId;
    if (!readPageId(pages, &pageId) || !readTagId(s, &tagId)) return false;
    switch (attachTag(s, pages, pageId, tagId)) {
    case TAG_OK:
        printf("Tag berhasil dipasang.\n");
        return true;
    case TAG_ALREADY_ATTACHED:
        printf("Tag sudah terpasang pada halaman tersebut.\n");
        return false;
    default:
        printf("Tag gagal dipasang: memori tidak cukup.\n");
        return false;
    }
}

boolean commandUntag(TagState *s, const Tree *pages) {
    ID pageId;
    ID tagId;
    if (!readPageId(pages, &pageId) || !readTagId(s, &tagId)) return false;
    if (detachTag(s, pages, pageId, tagId) != TAG_OK) {
        printf("Tag tidak terpasang pada halaman tersebut.\n");
        return false;
    }
    printf("Tag berhasil dilepas.\n");
    return true;
}

void commandPageTags(const TagState *s, const Tree *pages) {
    ID pageId;
    int i;
    boolean any = false;
    if (!readPageId(pages, &pageId)) return;
    for (i = 0; i < tagCount(s); i++) {
        const Tag *t = getTagAt(s, i);
        if (hasRelation(&s->relations, pageId, getTagId(t))) {
            printTag(t);
            printf("\n");
            any = true;
        }
    }
    if (!any) printf("Halaman belum memiliki tag.\n");
}

void commandTagPages(const TagState *s, const Tree *pages) {
    ID tagId;
    const MultilistRelation *r;
    if (!readTagId(s, &tagId)) return;
    r = getFirstRelationOfTag(findTagHeader(&s->relations, tagId));
    if (r == NULL) {
        printf("Tag belum dipakai halaman mana pun.\n");
        return;
    }
    for (; r != NULL; r = getNextRelationInTag(r)) {
        printPage(pages, getRelationPageId(r));
    }
}
