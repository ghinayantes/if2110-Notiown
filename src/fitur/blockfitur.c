#include "fitur/header/blockfitur.h"

#include <stdio.h>
#include <stdlib.h>

/* Operasi dasar ADT Stack: push/pop selalu bekerja di top (LIFO). */
static void pushHistory(BlockHistoryStack *stack, BlockHistoryEntry *entry) {
    entry->next = stack->top;
    stack->top = entry;
}

static BlockHistoryEntry *popHistory(BlockHistoryStack *stack) {
    BlockHistoryEntry *entry = stack->top;
    if (entry != NULL) stack->top = entry->next;
    return entry;
}

static void clearHistoryStack(BlockHistoryStack *stack) {
    BlockHistoryEntry *entry;
    while ((entry = popHistory(stack)) != NULL) free(entry);
}

void clearBlockHistory(Workspace *workspace) {
    clearHistoryStack(&workspace->undo);
    clearHistoryStack(&workspace->redo);
}

/* Simpan sebelum perubahan. Alokasi gagal tidak mengubah data/riwayat redo. */
static boolean recordBlockChange(Workspace *workspace, const Block *block, int position) {
    BlockHistoryEntry *entry = malloc(sizeof *entry);
    if (entry == NULL) return false;
    entry->block = *block;
    entry->position = position;
    pushHistory(&workspace->undo, entry);
    clearHistoryStack(&workspace->redo);
    return true;
}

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
    clearBlockHistory(workspace);
    workspace->dirty = true;
    *newId = blockId;
    return BLOCK_OK;
}

BlockStatus editBlock(Workspace *workspace, ID blockId, const char *text) {
    Block *block = findBlockById(workspace, blockId);

    if (block == NULL) return BLOCK_NOT_FOUND;
    if (!isBlockTextValid(text)) return BLOCK_TEXT_INVALID;
    if (strequal(getBlockText(block), text)) return BLOCK_OK;
    if (!recordBlockChange(workspace, block, getBlockPosition(workspace, blockId))) {
        return BLOCK_ALLOC_FAILED;
    }
    setBlockText(block, text);
    workspace->dirty = true;
    return BLOCK_OK;
}

BlockStatus checkBlock(Workspace *workspace, ID blockId, boolean checked) {
    Block *block = findBlockById(workspace, blockId);

    if (block == NULL) return BLOCK_NOT_FOUND;
    if (!isCheckBlock(block)) return BLOCK_NOT_CHECKLIST;
    if (checked != false && checked != true) return BLOCK_STATUS_INVALID;
    if (isBlockChecked(block) == checked) return BLOCK_OK;
    if (!recordBlockChange(workspace, block, getBlockPosition(workspace, blockId))) {
        return BLOCK_ALLOC_FAILED;
    }
    setBlockChecked(block, checked);
    workspace->dirty = true;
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
    if (position < 1 || position > listLength(pageBlocks->blocks)) return BLOCK_POSITION_INVALID;
    if (oldPosition == position) return BLOCK_OK;
    if (!recordBlockChange(workspace, block, oldPosition)) return BLOCK_ALLOC_FAILED;
    moveList(&pageBlocks->blocks, oldPosition, position);
    workspace->dirty = true;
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
    clearBlockHistory(workspace);
    workspace->dirty = true;
    return BLOCK_OK;
}

/* Keadaan saat ini disimpan kembali di elemen yang sama untuk operasi lawan.
   UNDO/REDO tidak memerlukan alokasi baru dan tidak merekam aksi tambahan. */
static BlockStatus restoreBlock(Workspace *workspace, BlockHistoryStack *source,
                                BlockHistoryStack *destination) {
    BlockHistoryEntry *entry = source->top;
    Block *block;
    Block current;
    PageBlocks *pageBlocks;
    int position;

    if (entry == NULL) return BLOCK_HISTORY_EMPTY;
    block = findBlockById(workspace, getBlockId(&entry->block));
    if (block == NULL) return BLOCK_NOT_FOUND;
    pageBlocks = findPageBlocks(workspace, getBlockPageId(block));
    position = getBlockPosition(workspace, getBlockId(block));
    if (pageBlocks == NULL || position == 0) return BLOCK_NOT_FOUND;
    if (!moveList(&pageBlocks->blocks, position, entry->position)) return BLOCK_POSITION_INVALID;

    current = *block;
    *block = entry->block;
    entry->block = current;
    entry->position = position;
    pushHistory(destination, popHistory(source));
    workspace->dirty = true;
    return BLOCK_OK;
}

BlockStatus undoBlock(Workspace *workspace) {
    return restoreBlock(workspace, &workspace->undo, &workspace->redo);
}

BlockStatus redoBlock(Workspace *workspace) {
    return restoreBlock(workspace, &workspace->redo, &workspace->undo);
}
