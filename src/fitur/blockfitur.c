#include "fitur/header/blockfitur.h"

#include <stdio.h>

static PageBlocks *findPageBlocks(const Workspace *workspace, ID pageId) {
    PageBlocks *entry = workspace->pageBlocks;

    if (!isPageAvailable(&workspace->pages, pageId)) return NULL;
    while (entry != NULL && entry->pageId != pageId.angka) entry = entry->next;
    return entry;
}

Block *findBlockById(const Workspace *workspace, ID blockId) {
    BlockEntry *entry = workspace->blockStorage;

    if (blockId.prefix != 'B' || blockId.angka < 1) return NULL;
    while (entry != NULL) {
        if (isEqualID(getBlockId(&entry->data), blockId)) return &entry->data;
        entry = entry->next;
    }
    return NULL;
}

const LinkedList *findBlocksByPage(const Workspace *workspace, ID pageId) {
    PageBlocks *entry = findPageBlocks(workspace, pageId);
    return (entry == NULL) ? NULL : &entry->blocks;
}

BlockStatus addBlock(Workspace *workspace, ID pageId, BlockType type,
                     int position, const char *text, ID *newId) {
    const LinkedList *blocks = findBlocksByPage(workspace, pageId);
    IDCounter nextCounter = workspace->counter;
    ID blockId;
    Block block;

    if (blocks == NULL) return BLOCK_PAGE_NOT_FOUND;
    if (type != BLOCK_TEXT && type != BLOCK_CHECK) return BLOCK_TYPE_INVALID;
    if (!isBlockTextValid(text)) return BLOCK_TEXT_INVALID;
    if (position < 1 || position > listLength(*blocks) + 1) return BLOCK_POSITION_INVALID;
    if (!takeID(&nextCounter, 'B', &blockId)) return BLOCK_COUNTER_FULL;
    if (findBlockById(workspace, blockId) != NULL) return BLOCK_ID_EXISTS;
    if (!createBlock(blockId, pageId, type, text, &block) ||
        !workspaceAddBlock(workspace, block, position)) return BLOCK_ALLOC_FAILED;

    workspace->counter = nextCounter;
    workspace->dirty = true;
    *newId = blockId;
    return BLOCK_OK;
}
