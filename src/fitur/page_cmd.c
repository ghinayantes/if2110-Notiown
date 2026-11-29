#include "fitur/header/page_cmd.h"

#include <stdio.h>

#include "io/header/input.h"

static boolean promptPageId(const char *prompt, ID *id) {
    char buf[MAX_LEN + 1];
    if (promptWord(prompt, buf) && parseIDPrefix(buf, 'P', id)) return true;
    puts("ID halaman tidak valid (contoh: P1).");
    return false;
}

static Page *findPage(Workspace *workspace, ID id) {
    TreeNode *node = findNode(workspace->pages, id.angka);
    return (node == NULL) ? NULL : (Page *)node->page;
}

boolean commandPageAdd(Workspace *workspace) {
    char title[MAX_LEN + 1];
    ID parentId, newId;
    Page page;

    if (!promptPageId("Masukkan ID parent:", &parentId)) return false;
    if (findNode(workspace->pages, parentId.angka) == NULL) {
        printf("Halaman tidak dapat dibuat: parent P%d tidak ditemukan.\n", parentId.angka);
        return false;
    }
    if (!promptText("Masukkan judul halaman:", title) || !isTitleValid(title)) {
        printf("Halaman tidak dapat dibuat: judul kosong atau lebih dari %d karakter.\n", MAX_LEN);
        return false;
    }
    if (!peekID(&workspace->counter, 'P', &newId) ||
        !createPage(newId, parentId, title, &page) ||
        !workspaceAddPage(workspace, page)) {
        puts("Halaman tidak dapat dibuat.");
        return false;
    }
    takeID(&workspace->counter, 'P', &newId);
    printf("Halaman P%d berhasil dibuat.\n", newId.angka);
    return true;
}

boolean commandPageTitle(Workspace *workspace) {
    char title[MAX_LEN + 1];
    ID id;
    Page *page;

    if (!promptPageId("Masukkan ID halaman:", &id)) return false;
    if (isP0(id)) {
        puts("Judul tidak dapat diubah: P0 (Workspace) tidak dapat diubah.");
        return false;
    }
    page = findPage(workspace, id);
    if (page == NULL) {
        printf("Judul tidak dapat diubah: halaman P%d tidak ditemukan.\n", id.angka);
        return false;
    }
    if (!promptText("Masukkan judul baru:", title) || !isTitleValid(title)) {
        printf("Judul tidak dapat diubah: judul kosong atau lebih dari %d karakter.\n", MAX_LEN);
        return false;
    }
    if (strequal(getPageTitle(page), title)) {
        printf("Judul halaman P%d tidak berubah.\n", id.angka);
        return false;
    }
    setPageTitle(page, title);
    printf("Judul halaman P%d berhasil diubah.\n", id.angka);
    return true;
}

static void printLocation(const TreeNode *node) {
    if (node->parent != NULL) {
        printLocation(node->parent);
        printf(" / ");
    }
    printf("%s", (node->page == NULL) ? "Workspace" : getPageTitle((Page *)node->page));
}

static void printTags(Workspace *workspace, ID pageId) {
    const MultilistPage *header = findPageHeader(&workspace->tags.relations, pageId);
    const MultilistRelation *rel = (header == NULL) ? NULL : getFirstRelationOfPage(header);
    const Tag *tag;

    printf("Tag:");
    if (rel == NULL) printf(" (kosong)");
    for (; rel != NULL; rel = getNextRelationInPage(rel)) {
        tag = findTagById(&workspace->tags, getRelationTagId(rel));
        if (tag != NULL) printf(" %s", getTagName(tag));
    }
    printf("\n");
}

static void printBlocks(Workspace *workspace, int pageId) {
    PageBlocks *pageBlocks = workspace->pageBlocks;
    LinkedListNode *node;
    Block *block;
    int pos = 1;

    while (pageBlocks != NULL && pageBlocks->pageId != pageId) pageBlocks = pageBlocks->next;
    node = (pageBlocks == NULL) ? NULL : pageBlocks->blocks.first;
    printf("Blok:%s\n", (node == NULL) ? " (kosong)" : "");
    for (; node != NULL; node = node->next, pos++) {
        block = node->block;
        if (isCheckBlock(block)) {
            printf("%d. [B%d] CHECK [%c] %s\n", pos, getBlockId(block).angka,
                   isBlockChecked(block) ? 'x' : ' ', getBlockText(block));
        } else {
            printf("%d. [B%d] TEXT %s\n", pos, getBlockId(block).angka, getBlockText(block));
        }
    }
}

boolean commandPageView(Workspace *workspace) {
    ID id;
    TreeNode *node, *child;
    Page *page;

    if (!promptPageId("Masukkan ID halaman:", &id)) return false;
    if (isP0(id)) {
        puts("P0 adalah Workspace, bukan halaman. Gunakan TREE untuk melihat seluruh jurnal.");
        return false;
    }
    node = findNode(workspace->pages, id.angka);
    if (node == NULL) {
        printf("Halaman P%d tidak ditemukan.\n", id.angka);
        return false;
    }
    page = (Page *)node->page;

    printf("[P%d] %s\n", id.angka, getPageTitle(page));
    printf("Parent: P%d\n", getParentId(page).angka);
    printf("Lokasi: ");
    printLocation(node);
    printf("\n");
    printTags(workspace, id);
    printBlocks(workspace, id.angka);
    printf("Subhalaman:%s\n", (node->firstChild == NULL) ? " (kosong)" : "");
    for (child = node->firstChild; child != NULL; child = child->nextSibling) {
        page = (Page *)child->page;
        printf("[P%d] %s\n", getPageId(page).angka, getPageTitle(page));
    }
    return false;
}
