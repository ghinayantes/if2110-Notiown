#include "fitur/header/savecommand.h"

#include <stdio.h>

#include "fitur/header/save.h"
#include "fitur/header/sysInit.h"
#include "io/header/input.h"

static boolean promptFolderPath(char *path) {
    printf("Masukkan folder konfigurasi:\n>>> ");
    fflush(stdout);

    if (!readConfigPath(path)) {
        printf("Input path tidak valid.\n");
        return false;
    }

    return true;
}

boolean commandSave(Workspace *workspace) {
    char path[MAX_CONFIG_PATH];

    if (workspace == NULL) {
        return false;
    }

    if (!promptFolderPath(path)) {
        return false;
    }

    if (!saveWorkspaceToFolder(path, workspace)) {
        printf("SAVE gagal. Pastikan folder tujuan belum ada dan dapat dibuat.\n");
        return false;
    }

    printf("Jurnal berhasil disimpan ke %s.\n", path);
    return false;
}

boolean commandLoad(Workspace *workspace) {
    char path[MAX_CONFIG_PATH];
    Workspace temp;
    Workspace old;

    if (workspace == NULL) {
        return false;
    }

    if (!promptFolderPath(path)) {
        return false;
    }

    if (!workspaceInit(&temp)) {
        printf("LOAD gagal: memori tidak cukup.\n");
        return false;
    }

    if (!loadWorkspaceFromFolder(path, &temp)) {
        printf("LOAD gagal. Konfigurasi tidak valid atau tidak dapat dibaca.\n");
        workspaceDestroy(&temp);
        return false;
    }

    if (!promptConfirm("Ganti jurnal saat ini? (Y/N)")) {
        printf("LOAD dibatalkan. Jurnal lama tetap digunakan.\n");
        workspaceDestroy(&temp);
        return false;
    }

    old = *workspace;
    *workspace = temp;
    workspace->dirty = false;

    workspaceDestroy(&old);

    printf("Jurnal berhasil dimuat dari %s.\n", path);
    return false;
}
