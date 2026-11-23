#include <stdio.h>

#include "fitur/header/workspace.h"
#include "fitur/header/sysInit.h"
#include "fitur/header/save.h"

int main(void) {
    Workspace workspace;
    Workspace loaded;
    boolean success;

    if (!workspaceInit(&workspace)) return 1;
    if (!workspaceInit(&loaded)) {
        workspaceDestroy(&workspace);
        return 1;
    }

    success = loadWorkspaceFromFolder("sample-data/jurnal", &workspace);
    printf("LOAD awal: %s\n", success ? "PASS" : "FAIL");

    if (success) {
        success = saveWorkspaceToFolder(
            "/tmp/nangornotes-f09-test", &workspace
        );
        printf("SAVE enam CSV: %s\n", success ? "PASS" : "FAIL");
    }

    if (success) {
        success = loadWorkspaceFromFolder(
            "/tmp/nangornotes-f09-test", &loaded
        );
        printf("LOAD hasil SAVE: %s\n", success ? "PASS" : "FAIL");
    }

    if (success) {
        printf("Jumlah Page: %d\n",
               subtreeSize(loaded.pages, 0));
        printf("Jumlah Tag: %d\n", tagCount(&loaded.tags));
    }

    workspaceDestroy(&loaded);
    workspaceDestroy(&workspace);

    return success ? 0 : 1;
}
