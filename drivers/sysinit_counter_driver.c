#include <stdio.h>
#include "fitur/header/sysInit.h"

int main(void) {
    Workspace workspace;

    if (!workspaceInit(&workspace)) {
        puts("Workspace gagal dibuat.");
        return 1;
    }

    if (loadWorkspaceCounter("sample-data/jurnal", &workspace)) {
        puts("LOAD jurnal: PASS");
        printf("Next Page: %d\n", getNextPage(&workspace.counter));
        printf("Next Block: %d\n", getNextBlock(&workspace.counter));
        printf("Next Tag: %d\n", getNextTag(&workspace.counter));
    } else {
        puts("LOAD jurnal: FAIL");
    }

    if (loadWorkspaceCounter("sample-data/kosong", &workspace)) {
        puts("LOAD kosong: PASS");
        printf("Next Page: %d\n", getNextPage(&workspace.counter));
        printf("Next Block: %d\n", getNextBlock(&workspace.counter));
        printf("Next Tag: %d\n", getNextTag(&workspace.counter));
    } else {
        puts("LOAD kosong: FAIL");
    }

    workspaceDestroy(&workspace);
    return 0;
}
