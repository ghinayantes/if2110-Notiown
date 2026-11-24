#include "fitur/header/pagemovefitur.h"
#include "fitur/header/blockfitur.h"

#include <stdlib.h>

static void countNode(const Workspace *workspace, const TreeNode *node, int *pages, int *blocks) {
    const LinkedList *list = findBlocksByPage(workspace, createID('P', node->pageId));
    const TreeNode *child;

    (*pages)++;
    if (list != NULL) *blocks +=listLength(*list);
    for (child = node->firstChild; child != NULL; child = child->nextSibling) {
        countNode(workspace, child, pages, blocks);
    }
}

void countPageSubtree(const Workspace *workspace, ID pageId, int *pages, int *blocks) {
    TreeNode *node = findNode(workspace->pages, pageId.angka);
    *pages = 0;*blocks = 0;
    if (node != NULL && pageId.angka >= 1) countNode(workspace, node, pages, blocks);
}

PageOpStatus movePage(Workspace *workspace, ID pageId, ID newParentId) {
    TreeNode *node;

    if (isP0(pageId)) return PAGEOP_IS_ROOT;
    node = findNode(workspace->pages, pageId.angka);
    if (node == NULL) return PAGEOP_NOT_FOUND;
    if (findNode(workspace->pages, newParentId.angka) == NULL) return PAGEOP_PARENT_NOT_FOUND;
    if (isEqualID(pageId, newParentId)) return PAGEOP_MOVE_TO_SELF;
    if (isInSubtree(workspace->pages, pageId.angka, newParentId.angka)) return PAGEOP_MOVE_INTO_SUBTREE;
    if (node->parent->pageId == newParentId.angka) return PAGEOP_SAME_PARENT;
    if (!moveNode(&workspace->pages, pageId.angka, newParentId.angka)) return PAGEOP_FAILED;

    setPageParent((Page *)node->page, newParentId);
    return PAGEOP_OK;
}

static void deletePageData(Workspace *workspace, int pageId) {
    ID id = createID('P', pageId);
    PageBlocks **pbLink = &workspace->pageBlocks;
    BlockEntry **blockLink = &workspace->blockStorage;
    PageEntry **pageLink = &workspace->pageStorage;
    PageBlocks *pb;
    BlockEntry *block;
    PageEntry *entry;

    while (*pbLink != NULL && (*pbLink)->pageId != pageId) pbLink = &(*pbLink)->next;
    if (*pbLink != NULL) {
        pb = *pbLink;
        *pbLink = pb->next;
        clearList(&pb->blocks);
        free(pb);
    }
    while (*blockLink != NULL) {
        if (getBlockPageId(&(*blockLink)->data).angka == pageId) {
            block = *blockLink;
            *blockLink = block->next;
            free(block);
        } else {
            blockLink = &(*blockLink)->next;
        }
    }

    deleteVertex(&workspace->links, pageId);
    removePageTags(&workspace->tags, id);

    while (*pageLink != NULL && (*pageLink)->data.pageId.angka != pageId) pageLink = &(*pageLink)->next;
    if (*pageLink != NULL) {
        entry = *pageLink;
        *pageLink = entry->next;
        free(entry);
    }
}

static void deleteSubtreeData(Workspace *workspace, const TreeNode *node) {
    const TreeNode *child;

    for (child = node->firstChild; child != NULL; child = child->nextSibling) {
        deleteSubtreeData(workspace, child);
    }
    deletePageData(workspace, node->pageId);
}

PageOpStatus deletePage(Workspace *workspace, ID pageId) {
    TreeNode *node;

    if (isP0(pageId)) return PAGEOP_IS_ROOT;
    node = findNode(workspace->pages, pageId.angka);
    if (node == NULL) return PAGEOP_NOT_FOUND;

    deleteSubtreeData(workspace, node);
    deleteNode(&workspace->pages, pageId.angka);
    return PAGEOP_OK;
}
