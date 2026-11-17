#include <stdio.h>
#include "fitur/sysInit.h"

static int testFolder(const char *path,
                      int expectedPages,
                      int expectedBlocks,
                      int expectedTags) {
    Workspace w;
    BlockEntry *block;
    TagEntry *tag;
    int pages, blocks = 0, tags = 0;
    boolean valid;

    if (!workspaceInit(&w)) {
        puts("Workspace init gagal.");
        return 1;
    }

    valid = loadWorkspaceCounter(path, &w) &&
            loadWorkspacePages(path, &w) &&
            loadWorkspaceTags(path, &w) &&
            loadWorkspaceBlocks(path, &w) &&
            loadWorkspaceLinks(path, &w) &&
            loadWorkspacePageTags(path, &w);

    pages = subtreeSize(w.pages, 0);

    for (block = w.blockStorage; block != NULL;
         block = block->next) {
        blocks++;
    }

    for (tag = w.tagStorage; tag != NULL;
         tag = tag->next) {
        tags++;
    }

    printf("%s: %s\n", path,
           valid &&
           pages == expectedPages &&
           blocks == expectedBlocks &&
           tags == expectedTags ? "PASS" : "FAIL");

    printf("Pages: %d, Blocks: %d, Tags: %d\n",
           pages, blocks, tags);

    workspaceDestroy(&w);

    return valid &&
           pages == expectedPages &&
           blocks == expectedBlocks &&
           tags == expectedTags ? 0 : 1;
}

int main(void) {
    int result = 0;

    result |= testFolder("sample-data/jurnal", 3, 3, 2);
    result |= testFolder("sample-data/kosong", 0, 0, 0);

    return result;
}
