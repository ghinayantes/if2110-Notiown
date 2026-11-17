#include "fitur/journal.h"

#include <stdlib.h>

#include "adt/header/sederhana/block.h"
#include "adt/header/linkedlist/linkedlist.h"


static void freePageBlocks(Page *page) {
    LinkedList *blocks = getPageBlocks(page);
    struct Block *block;

    while (deleteList(blocks, 1, &block)) {
        free(block);
    }
}


static void freePageVisitor(TreeNode *node, int level, void *context) {
    (void)level;
    (void)context;
    if (node->page != NULL) {
        freePageBlocks(node->page);
        free(node->page);
        node->page = NULL;
    }
}

boolean createJournal(Journal *j) {
    resetCounter(&j->counter);
    createGraph(&j->links);
    createMultilist(&j->pageTags);
    j->dirty = false;
    return createTree(&j->pages);
}

void clearJournal(Journal *j) {
    if (j->pages.root != NULL) {
        preorderTree(j->pages, 0, freePageVisitor, NULL);
        clearTree(&j->pages);
    }
    clearGraph(&j->links);
    clearMultilist(&j->pageTags);
    resetCounter(&j->counter);
    j->dirty = false;
}

Page *journalFindPage(const Journal *j, ID pageId) {
    TreeNode *node;

    if (pageId.prefix != 'P' || pageId.angka < 1) {
        return NULL;
    }
    node = findNode(j->pages, pageId.angka);
    return (node == NULL) ? NULL : node->page;
}

boolean journalIsValidParent(const Journal *j, ID id) {
    if (id.prefix != 'P' || id.angka < 0) {
        return false;
    }
    return findNode(j->pages, id.angka) != NULL;
}

JournalStatus journalInsertPage(Journal *j, ID pageId, ID parentId, const char *title) {
    Page *page;

    if (!journalIsValidParent(j, parentId)) {
        return JOURNAL_PARENT_NOT_FOUND;
    }
    if (pageId.prefix != 'P' || pageId.angka < 1 || findNode(j->pages, pageId.angka) != NULL) {
        return JOURNAL_ID_TAKEN;
    }
    if (!isTitleValid(title)) {
        return JOURNAL_INVALID_TITLE;
    }

    page = malloc(sizeof *page);
    if (page == NULL) {
        return JOURNAL_NO_MEMORY;
    }
    if (!createPage(pageId, parentId, title, page)) {
        free(page);
        return JOURNAL_INVALID_TITLE;
    }

    if (!addNode(&j->pages, parentId.angka, pageId.angka, page)) {
        free(page);
        return JOURNAL_NO_MEMORY;
    }
    if (!addVertex(&j->links, pageId.angka)) {
        deleteNode(&j->pages, pageId.angka);
        free(page);
        return JOURNAL_NO_MEMORY;
    }
    if (!addPageHeader(&j->pageTags, pageId)) {
        deleteVertex(&j->links, pageId.angka);
        deleteNode(&j->pages, pageId.angka);
        free(page);
        return JOURNAL_NO_MEMORY;
    }
    return JOURNAL_OK;
}

JournalStatus journalAddPage(Journal *j, ID parentId, const char *title, ID *newId) {
    ID id;
    JournalStatus status;

    if (!journalIsValidParent(j, parentId)) {
        return JOURNAL_PARENT_NOT_FOUND;
    }
    if (!isTitleValid(title)) {
        return JOURNAL_INVALID_TITLE;
    }
    if (!peekID(&j->counter, 'P', &id) || getNextPage(&j->counter) == MAX_INT) {
        return JOURNAL_ID_EXHAUSTED;
    }

    status = journalInsertPage(j, id, parentId, title);
    if (status != JOURNAL_OK) {
        return status;
    }
    takeID(&j->counter, 'P', &id);
    *newId = id;
    j->dirty = true;
    return JOURNAL_OK;
}

const char *journalTagName(const Journal *j, ID tagId) {
    (void)j;
    (void)tagId;
    return NULL;
}
