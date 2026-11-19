#include <stdio.h>
#include "fitur/header/sysInit.h"

static void testFolder(const char *path, int expected) {
    Workspace workspace;
    int count;

    if (!workspaceInit(&workspace)) {
        puts("Workspace init gagal.");
        return;
    }

    if (!loadWorkspaceCounter(path, &workspace) ||
        !loadWorkspacePages(path, &workspace)) {
        printf("%s: LOAD FAIL\n", path);
        workspaceDestroy(&workspace);
        return;
    }

    count = subtreeSize(workspace.pages, 0);

    printf("%s: %s (jumlah halaman: %d)\n",
           path,
           count == expected ? "PASS" : "FAIL",
           count);

    workspaceDestroy(&workspace);
}

int main(void) {
    testFolder("sample-data/jurnal", 3);
    testFolder("sample-data/kosong", 0);
    return 0;
}
