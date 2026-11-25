#include "fitur/header/workspace.h"
#include "fitur/header/blockfitur.h"
#include <stdio.h>
#include <stdlib.h>

boolean workspaceInit(Workspace *workspace) {
    if (workspace == NULL) {
        return false;
    }

    resetCounter(&workspace->counter);
    workspace->dirty = false;
    createGraph(&workspace->links);
    createTagState(&workspace->tags);

    workspace->pageStorage = NULL;
    workspace->blockStorage = NULL;
    workspace->pages.root = NULL;
    workspace->pageBlocks = NULL;
    workspace->undo.top = NULL;
    workspace->redo.top = NULL;

    if (!createTree(&workspace->pages)) {
        return false;
    }

    return true;
}

void workspaceDestroy(Workspace *workspace) {
    PageEntry *page;
    BlockEntry *block;
    PageBlocks *pageBlocks;

    if (workspace == NULL) {
        return;
    }

    clearBlockHistory(workspace);
    clearGraph(&workspace->links);
    clearTree(&workspace->pages);
    clearTagState(&workspace->tags);

    while (workspace->pageBlocks != NULL) {
        pageBlocks = workspace->pageBlocks;
        workspace->pageBlocks = pageBlocks->next;

        clearList(&pageBlocks->blocks);
        free(pageBlocks);
    }

    while (workspace->pageStorage != NULL) {
        page = workspace->pageStorage;
        workspace->pageStorage = page->next;
        free(page);
    }

    while (workspace->blockStorage != NULL) {
        block = workspace->blockStorage;
        workspace->blockStorage = block->next;
        free(block);
    }

    resetCounter(&workspace->counter);
    workspace->dirty = false;
}

boolean workspaceAddPage(Workspace *workspace, Page page) {
    PageEntry *entry;
    PageBlocks *blocks;
    int pageId = page.pageId.angka;
    int parentId = page.parentId.angka;

    if (workspace == NULL || pageId <= 0) {
        return false;
    }

    if (findNode(workspace->pages, pageId) != NULL ||
        findNode(workspace->pages, parentId) == NULL) {
        return false;
    }

    entry = malloc(sizeof(PageEntry));
    if (entry == NULL) {
        return false;
    }

    blocks = malloc(sizeof(PageBlocks));
    if (blocks == NULL) {
        free(entry);
        return false;
    }

    entry->data = page;
    blocks->pageId = pageId;
    createList(&blocks->blocks);

    if (!addNode(&workspace->pages, parentId, pageId, &entry->data)) {
        free(blocks);
        free(entry);
        return false;
    }

    if (!addVertex(&workspace->links, pageId)) {
        deleteNode(&workspace->pages, pageId);
        free(blocks);
        free(entry);
        return false;
    }

    entry->next = workspace->pageStorage;
    workspace->pageStorage = entry;

    blocks->next = workspace->pageBlocks;
    workspace->pageBlocks = blocks;

    return true;
}

boolean workspaceAddBlock(Workspace *workspace, Block block, int position) {
    BlockEntry *entry;
    BlockEntry *current;
    PageBlocks *pageBlocks;

    if (workspace == NULL ||
        block.blockId.prefix != 'B' ||
        block.blockId.angka <= 0 ||
        block.pageId.prefix != 'P' ||
        block.pageId.angka <= 0) {
        return false;
    }

    current = workspace->blockStorage;
    while (current != NULL) {
        if (current->data.blockId.angka == block.blockId.angka) {
            return false;
        }
        current = current->next;
    }

    pageBlocks = workspace->pageBlocks;
    while (pageBlocks != NULL &&
           pageBlocks->pageId != block.pageId.angka) {
        pageBlocks = pageBlocks->next;
    }

    if (pageBlocks == NULL) {
        return false;
    }

    if (position < 1 ||
        position > listLength(pageBlocks->blocks) + 1) {
        return false;
    }

    entry = malloc(sizeof(BlockEntry));
    if (entry == NULL) {
        return false;
    }

    entry->data = block;

    if (!insertList(&pageBlocks->blocks, &entry->data, position)) {
        free(entry);
        return false;
    }

    entry->next = workspace->blockStorage;
    workspace->blockStorage = entry;

    return true;
}
