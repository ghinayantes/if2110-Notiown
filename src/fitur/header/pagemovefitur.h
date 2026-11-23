#ifndef PAGEMOVEFITUR_H
#define PAGEMOVEFITUR_H

#include "fitur/header/workspace.h"

typedef enum {
    PAGEOP_OK,
    PAGEOP_IS_ROOT,
    PAGEOP_NOT_FOUND,
    PAGEOP_PARENT_NOT_FOUND,
    PAGEOP_MOVE_TO_SELF,
    PAGEOP_MOVE_INTO_SUBTREE,
    PAGEOP_SAME_PARENT,
    PAGEOP_FAILED
} PageOpStatus;

/* itung jumlah halaman dan blok di subtree pageId  */
void countPageSubtree(const Workspace *workspace, ID pageId, int *pages, int *blocks);

/* PAGEMOVE: memindahkan page beserta subtree tolak siklus */
PageOpStatus movePage(Workspace *workspace, ID pageId, ID newParentId);

/* PAGEDELETE: menghapus cascade dan tag tetap di katalog */
PageOpStatus deletePage(Workspace *workspace, ID pageId);

#endif
