#include "fitur/header/jurnal.h"

#include <stdlib.h>

boolean createJurnal(Jurnal *j) {
    if (!createTree(&j->pages)) return false;
    createGraph(&j->links);
    createTagState(&j->tags);
    resetCounter(&j->counter);
    j->dirty = false;
    return true;
}

static void freePage(TreeNode *node, int level, void *context) {
    (void)level;
    (void)context;
    free(node->page);
    node->page = NULL;
}

void clearJurnal(Jurnal *j) {
    if (j->pages.root != NULL) preorderTree(j->pages, 0, freePage, NULL);
    clearTree(&j->pages);
    clearGraph(&j->links);
    clearTagState(&j->tags);
    j->dirty = false;
}

boolean resetJurnal(Jurnal *j) {
    clearJurnal(j);
    return createJurnal(j);
}
