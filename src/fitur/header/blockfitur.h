#ifndef BLOCKFITUR_H
#define BLOCKFITUR_H

#include "fitur/header/workspace.h"

typedef enum {
    BLOCK_OK,
    BLOCK_PAGE_NOT_FOUND,
    BLOCK_NOT_FOUND,
    BLOCK_POSITION_INVALID,
    BLOCK_TYPE_INVALID,
    BLOCK_TEXT_INVALID,
    BLOCK_NOT_CHECKLIST,
    BLOCK_COUNTER_FULL,
    BLOCK_ID_EXISTS,
    BLOCK_ALLOC_FAILED
} BlockStatus;

/* I.S. workspace sudah diinisialisasi.
   Mengembalikan referensi blok, atau NULL jika ID invalid/tidak tersedia. */
Block *findBlockById(const Workspace *workspace, ID blockId);

/* I.S. workspace sudah diinisialisasi.
   Mengembalikan list blok halaman, atau NULL jika halaman invalid/tidak ada. */
const LinkedList *findBlocksByPage(const Workspace *workspace, ID pageId);

/* BLOCKADD. I.S. workspace valid; text dan newId tidak NULL.
   F.S. Jika berhasil, blok disisipkan, *newId diisi, counter naik, dan dirty true.
        Jika gagal, seluruh data, counter, dan *newId tidak berubah. */
BlockStatus addBlock(Workspace *workspace, ID pageId, BlockType type,
                     int position, const char *text, ID *newId);

#endif
