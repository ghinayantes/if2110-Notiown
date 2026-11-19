
#include <stdio.h>
#include "fitur/header/workspace.h"

int main(void) {
    Workspace workspace;
    Page p1, pDuplikat, pInvalid;
    ID idP1 = {'P', 1};
    ID idP3 = {'P', 3};
    ID idP0 = {'P', 0};
    ID idP99 = {'P', 99};

    Block b1, bDuplikat;
    ID idB1 = {'B', 1};
    ID idT1 = {'T', 1};
    ID idT2 = {'T', 2};

    if (!workspaceInit(&workspace)) {
        puts("Gagal menginisialisasi Workspace.");
        return 1;
    }

    createPage(idP1, idP0, "Jurnal Anomali", &p1);
    printf("Test 1 (P1 valid): %s\n",
           workspaceAddPage(&workspace, p1) ? "PASS" : "FAIL");

    createPage(idP1, idP0, "Duplikat", &pDuplikat);
    printf("Test 2 (ID duplikat): %s\n",
           !workspaceAddPage(&workspace, pDuplikat) ? "PASS" : "FAIL");

    createPage(idP3, idP99, "Halaman Invalid", &pInvalid);
    printf("Test 3 (parent invalid): %s\n",
           !workspaceAddPage(&workspace, pInvalid) ? "PASS" : "FAIL");

    printf("Test 4 (jumlah halaman): %s\n",
           subtreeSize(workspace.pages, 0) == 1 ? "PASS" : "FAIL");
           
    if (!createBlock(idB1, idP1, BLOCK_TEXT,
                    "Portal ditemukan.", &b1)) {
        puts("Gagal membuat objek B1.");
        workspaceDestroy(&workspace);
        return 1;
    }

    printf("Test 5 (Block valid): %s\n",
        workspaceAddBlock(&workspace, b1, 1) ? "PASS" : "FAIL");

    if (!createBlock(idB1, idP1, BLOCK_TEXT,
                    "Duplikat", &bDuplikat)) {
        puts("Gagal membuat objek duplikat.");
        workspaceDestroy(&workspace);
        return 1;
    }

    printf("Test 6 (Block duplikat): %s\n",
        !workspaceAddBlock(&workspace, bDuplikat, 2) ? "PASS" : "FAIL");

    printf("Test 7 (posisi invalid): %s\n",
        !workspaceAddBlock(&workspace, b1, 99) ? "PASS" : "FAIL");

    printf("Test 8 (jumlah Block): %s\n",
        workspace.blockStorage != NULL &&
        workspace.blockStorage->next == NULL ? "PASS" : "FAIL");

    printf("Test 9 (Tag valid): %s\n",
        restoreTag(&workspace.tags, idT1, "anomali") == TAG_OK ? "PASS" : "FAIL");

    printf("Test 10 (nama Tag duplikat): %s\n",
        restoreTag(&workspace.tags, idT2, "anomali") == TAG_NAME_EXISTS ? "PASS" : "FAIL");

    printf("Test 11 (jumlah Tag): %s\n",
        tagCount(&workspace.tags) == 1 ? "PASS" : "FAIL");

    printf("Test 12 (relasi Tag): %s\n",
        attachTag(&workspace.tags, &workspace.pages, idP1, idT1) == TAG_OK &&
        countPagesOfTag(&workspace.tags, idT1) == 1 ? "PASS" : "FAIL");

    workspaceDestroy(&workspace);

    return 0;
}
