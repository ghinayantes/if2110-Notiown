#include "fitur/header/linkfitur.h"

static LinkStatus validateEndpoints(const Workspace *workspace, ID sourceId, ID targetId) {
    if (!isPageAvailable(&workspace->pages, sourceId)) return LINK_SOURCE_NOT_FOUND;
    if (!isPageAvailable(&workspace->pages, targetId)) return LINK_TARGET_NOT_FOUND;
    if (isEqualID(sourceId, targetId)) return LINK_SELF;
    return LINK_OK;
}

LinkStatus addLink(Workspace *workspace, ID sourceId, ID targetId) {
    LinkStatus status = validateEndpoints(workspace, sourceId, targetId);

    if (status != LINK_OK) return status;
    if (hasEdge(workspace->links, sourceId.angka, targetId.angka)) return LINK_EXISTS;
    if (!addEdge(&workspace->links, sourceId.angka, targetId.angka)) return LINK_ALLOC_FAILED;
    workspace->dirty = true;
    return LINK_OK;
}

LinkStatus removeLink(Workspace *workspace, ID sourceId, ID targetId) {
    LinkStatus status = validateEndpoints(workspace, sourceId, targetId);

    if (status != LINK_OK) return status;
    if (!deleteEdge(&workspace->links, sourceId.angka, targetId.angka)) return LINK_NOT_FOUND;
    workspace->dirty = true;
    return LINK_OK;
}
