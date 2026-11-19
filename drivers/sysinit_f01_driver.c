#include <stdio.h>
#include "fitur/header/sysInit.h"

int main(void) {
    Workspace workspace;

    if (!workspaceInit(&workspace)) {
        puts("Gagal membuat Workspace.");
        return 1;
    }

    if (!initializeNotes(&workspace)) {
        workspaceDestroy(&workspace);
        return 1;
    }

    puts("F01 berhasil dijalankan.");

    workspaceDestroy(&workspace);
    return 0;
}
