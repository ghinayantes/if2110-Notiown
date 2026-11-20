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
    BLOCK_STATUS_INVALID,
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

/* I.S. workspace sudah diinisialisasi.
   Mengembalikan posisi blok pada halaman pemiliknya, atau 0 jika tidak ada. */
int getBlockPosition(const Workspace *workspace, ID blockId);

/* BLOCKADD. I.S. workspace valid; text dan newId tidak NULL.
   F.S. Jika berhasil, blok disisipkan, *newId diisi, counter naik, dan dirty true.
        Jika gagal, seluruh data, counter, dan *newId tidak berubah. */
BlockStatus addBlock(Workspace *workspace, ID pageId, BlockType type,
                     int position, const char *text, ID *newId);

/* BLOCKEDIT. I.S. workspace valid; text tidak NULL.
   F.S. Teks valid mengganti teks blok tanpa mengubah ID, pemilik, tipe, atau status.
        Input invalid tidak mengubah data. Dirty true hanya jika teks berubah. */
BlockStatus editBlock(Workspace *workspace, ID blockId, const char *text);

/* CHECK. I.S. workspace valid.
   F.S. Checklist mendapat status false (TODO) atau true (DONE), tanpa mengubah teks.
        TEXT/status invalid ditolak. Status sama tidak menambah perubahan. */
BlockStatus checkBlock(Workspace *workspace, ID blockId, boolean checked);

/* BLOCKMOVE. I.S. workspace valid.
   F.S. Blok dipindah pada halaman yang sama jika posisi 1..n.
        Posisi sama tetap berhasil tanpa dirty. Input invalid tidak mengubah data. */
BlockStatus moveBlock(Workspace *workspace, ID blockId, int position);

/* BLOCKDELETE. I.S. workspace valid.
   F.S. Node list dan storage blok dihapus, dirty true; counter tidak turun.
        ID invalid/tidak tersedia ditolak. Referensi blok terhapus tidak berlaku. */
BlockStatus deleteBlock(Workspace *workspace, ID blockId);

#endif
