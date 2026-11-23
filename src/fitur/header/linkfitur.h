#ifndef LINKFITUR_H
#define LINKFITUR_H

#include "fitur/header/workspace.h"

typedef enum {
    LINK_OK,
    LINK_SOURCE_NOT_FOUND,
    LINK_TARGET_NOT_FOUND,
    LINK_SELF,
    LINK_EXISTS,
    LINK_NOT_FOUND,
    LINK_ALLOC_FAILED
} LinkStatus;

/* LINK. I.S. workspace sudah diinisialisasi dan valid.
   F.S. Jika kedua halaman tersedia (bukan P0), berbeda, dan link belum ada,
        edge sourceId -> targetId ditambahkan dan dirty menjadi true.
        Siklus diperbolehkan. Jika gagal, seluruh data tetap.
        Parent, blok, tag, dan counter ID tidak berubah. */
LinkStatus addLink(Workspace *workspace, ID sourceId, ID targetId);

/* UNLINK. I.S. workspace sudah diinisialisasi dan valid.
   F.S. Jika link tersedia, hanya edge sourceId -> targetId dihapus
        dan dirty menjadi true. Arah sebaliknya tidak ikut terhapus.
        Jika gagal, seluruh data tetap. Halaman dan counter tidak berubah. */
LinkStatus removeLink(Workspace *workspace, ID sourceId, ID targetId);

#endif
