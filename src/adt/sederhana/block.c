#include "adt/header/sederhana/block.h"

#include <stdio.h>

boolean isBlockTextValid(const char *text) {
    return !isstrblank(text) && strlength(text) <= MAX_LEN && !strhasnewline(text);
}

boolean createBlock(ID blockId, ID pageId, BlockType type, const char *text, Block *hasil) {
    Block temp;
    if (blockId.prefix != 'B' || blockId.angka < 1) {
        return false;
    }
    if (pageId.prefix != 'P' || pageId.angka < 1) {
        return false;
    }
    if (type != BLOCK_TEXT && type != BLOCK_CHECK) {
        return false;
    }
    if (!isBlockTextValid(text)) {
        return false;
    }
    if (strcopy(temp.text, text) == NULL) {
        return false;
    }
    temp.blockId = blockId;
    temp.pageId = pageId;
    temp.type = type;
    temp.checked = false;
    *hasil = temp;
    return true;
}

boolean setBlockText(Block *b, const char *text) {
    if (!isBlockTextValid(text)) {
        return false;
    }
    return strcopy(b->text, text) != NULL;
}

boolean setBlockChecked(Block *b, boolean status) {
    if (b->type != BLOCK_CHECK) {
        return false;
    }
    b->checked = status;
    return true;
}

boolean isCheckBlock(const Block *b) {
    return b->type == BLOCK_CHECK;
}

ID getBlockId(const Block *b) {
    return b->blockId;
}

ID getBlockPageId(const Block *b) {
    return b->pageId;
}

BlockType getBlockType(const Block *b) {
    return b->type;
}

const char *getBlockText(const Block *b) {
    return b->text;
}

boolean isBlockChecked(const Block *b) {
    return b->checked;
}

boolean parseBlockType(const char *s, BlockType *hasil) {
    if (strequal(s, "TEXT")) {
        *hasil = BLOCK_TEXT;
        return true;
    }
    if (strequal(s, "CHECK")) {
        *hasil = BLOCK_CHECK;
        return true;
    }
    return false;
}

boolean parseBlockStatus(const char *s, boolean *hasil) {
    if (strequal(s, "TODO")) {
        *hasil = false;
        return true;
    }
    if (strequal(s, "DONE")) {
        *hasil = true;
        return true;
    }
    return false;
}