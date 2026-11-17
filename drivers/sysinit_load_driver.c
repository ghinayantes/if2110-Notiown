#include <stdio.h>
#include "fitur/sysInit.h"

static int checkWorkspace(
    Workspace *w,
    int pages,
    int blocks,
    int tags
) {
    int pageCount = subtreeSize(w->pages, 0);
    int blockCount = 0;
    int tagCount = 0;
    BlockEntry *b;
    TagEntry *t;

    for (b = w->blockStorage; b != NULL; b = b->next) {
        blockCount++;
    }

    for (t = w->tagStorage; t != NULL; t = t->next) {
        tagCount++;
    }

    return pageCount == pages &&
           blockCount == blocks &&
           tagCount == tags;
}

int main(void) {
    Workspace w;
    boolean success;
    int failures = 0;

    if (!workspaceInit(&w)) {
        puts("Workspace init gagal.");
        return 1;
    }

    success = loadWorkspaceFromFolder("sample-data/jurnal", &w);

    printf("Test 1 (LOAD jurnal): %s\n",
           success && checkWorkspace(&w, 3, 3, 2)
           ? "PASS" : "FAIL");

    if (!(success && checkWorkspace(&w, 3, 3, 2))) {
        failures++;
    }

    success = loadWorkspaceFromFolder(
    "/tmp/nangornotes-rollback-test", &w
    );

    printf("Test 2 (rollback): %s\n",
           !success && checkWorkspace(&w, 3, 3, 2)
           ? "PASS" : "FAIL");

    if (success || !checkWorkspace(&w, 3, 3, 2)) {
        failures++;
    }

    success = loadWorkspaceFromFolder("sample-data/kosong", &w);

    printf("Test 3 (LOAD kosong): %s\n",
           success && checkWorkspace(&w, 0, 0, 0)
           ? "PASS" : "FAIL");

    if (!(success && checkWorkspace(&w, 0, 0, 0))) {
        failures++;
    }

    workspaceDestroy(&w);

    printf("Total gagal: %d\n", failures);
    return failures == 0 ? 0 : 1;
}
