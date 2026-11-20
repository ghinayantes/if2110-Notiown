#include "fitur/header/blockfitur.h"

#include <stdio.h>
#include <stdlib.h>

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

int getBlockPosition(const Workspace *workspace, ID blockId) {
    Block *block = findBlockById(workspace, blockId);
    const LinkedList *blocks;
    const LinkedListNode *node;
    int position = 1;

    if (block == NULL) return 0;
    blocks = findBlocksByPage(workspace, getBlockPageId(block));
    if (blocks == NULL) return 0;
    for (node = blocks->first; node != NULL; node = node->next, position++) {
        if (node->block == block) return position;
    }
    return 0;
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

BlockStatus editBlock(Workspace *workspace, ID blockId, const char *text) {
    Block *block = findBlockById(workspace, blockId);
    boolean changed;

    if (block == NULL) return BLOCK_NOT_FOUND;
    changed = !strequal(getBlockText(block), text);
    if (!setBlockText(block, text)) return BLOCK_TEXT_INVALID;
    if (changed) workspace->dirty = true;
    return BLOCK_OK;
}

BlockStatus checkBlock(Workspace *workspace, ID blockId, boolean checked) {
    Block *block = findBlockById(workspace, blockId);

    if (block == NULL) return BLOCK_NOT_FOUND;
    if (!isCheckBlock(block)) return BLOCK_NOT_CHECKLIST;
    if (checked != false && checked != true) return BLOCK_STATUS_INVALID;
    if (isBlockChecked(block) != checked) workspace->dirty = true;
    setBlockChecked(block, checked);
    return BLOCK_OK;
}

BlockStatus moveBlock(Workspace *workspace, ID blockId, int position) {
    Block *block = findBlockById(workspace, blockId);
    PageBlocks *pageBlocks;
    int oldPosition;

    if (block == NULL) return BLOCK_NOT_FOUND;
    pageBlocks = findPageBlocks(workspace, getBlockPageId(block));
    oldPosition = getBlockPosition(workspace, blockId);
    if (pageBlocks == NULL || oldPosition == 0) return BLOCK_NOT_FOUND;
    if (!moveList(&pageBlocks->blocks, oldPosition, position)) return BLOCK_POSITION_INVALID;
    if (oldPosition != position) workspace->dirty = true;
    return BLOCK_OK;
}

BlockStatus deleteBlock(Workspace *workspace, ID blockId) {
    Block *block = findBlockById(workspace, blockId);
    Block *removed;
    BlockEntry **link = &workspace->blockStorage;
    BlockEntry *entry;
    PageBlocks *pageBlocks;
    int position;

    if (block == NULL) return BLOCK_NOT_FOUND;
    pageBlocks = findPageBlocks(workspace, getBlockPageId(block));
    position = getBlockPosition(workspace, blockId);
    if (pageBlocks == NULL || position == 0) return BLOCK_NOT_FOUND;
    while (*link != NULL && &(*link)->data != block) link = &(*link)->next;
    if (*link == NULL) return BLOCK_NOT_FOUND;
    if (!deleteList(&pageBlocks->blocks, position, &removed)) return BLOCK_NOT_FOUND;

    entry = *link;
    *link = entry->next;
    free(entry);
    workspace->dirty = true;
    return BLOCK_OK;
}
