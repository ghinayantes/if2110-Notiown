#ifndef LINKPATHFITUR_H
#define LINKPATHFITUR_H

#include "fitur/header/workspace.h"

typedef enum {
    LINKPATH_OK,
    LINKPATH_NOT_FOUND,
    LINKPATH_FAILED
} LinkPathStatus;

/* BFS dgn mengikuti arah link (tetangga dikunjungi menurut id) naik */
LinkPathStatus findLinkPath(const Workspace *workspace, ID sourceId, ID targetId, int **path, int *count);

#endif
