#include "fitur/header/encryptedcommand.h"

#include <stdio.h>
#include <stdint.h>

#include "fitur/header/encryptedstorage.h"
#include "fitur/header/sysInit.h"
#include "io/header/input.h"
#include "adt/header/sederhana/string.h"

static void deriveKey(const char *password, uint32_t key[4]) {
    int i, j;

    for (i = 0; i < 4; i++) {
        key[i] = UINT32_C(2166136261) ^ (uint32_t)i;

        for (j = 0; password[j] != '\0'; j++) {
            key[i] ^= (uint8_t)password[j];
            key[i] *= UINT32_C(16777619);
        }

        key[i] ^= (uint32_t)(i + 1);
    }
}

static boolean readEncryptedInput(
    char *path,
    uint32_t key[4]
) {
    char password[MAX_LEN + 1];
    int i;

    printf("Masukkan folder konfigurasi:\n>>> ");
    fflush(stdout);

    if (!readConfigPath(path)) {
        puts("Input path tidak valid.");
        return false;
    }

    if (!promptWord("Masukkan kunci enkripsi:", password)) {
        puts("Kunci tidak valid.");
        return false;
    }

    deriveKey(password, key);

    for (i = 0; i <= MAX_LEN; i++) {
        password[i] = '\0';
    }

    return true;
}

boolean commandSaveEncrypted(Workspace *workspace) {
    char path[MAX_CONFIG_PATH];
    uint32_t key[4];

    if (workspace == NULL) {
        return false;
    }

    if (!readEncryptedInput(path, key)) {
        return false;
    }

    if (!saveEncryptedWorkspace(path, workspace, key)) {
        puts("SAVE_ENCRYPTED gagal.");
        return false;
    }

    workspace->dirty = false;
    printf("Jurnal terenkripsi berhasil disimpan ke %s.\n", path);
    return false;
}

boolean commandLoadEncrypted(Workspace *workspace) {
    char path[MAX_CONFIG_PATH];
    uint32_t key[4];
    Workspace temp;
    Workspace old;
    const PageEntry *page;
    const PageBlocks *pageBlocks;
    const LinkedListNode *block;
    int pageCount = 0;
    int blockCount = 0;

    if (workspace == NULL) {
        return false;
    }

    if (!readEncryptedInput(path, key)) {
        return false;
    }

    if (!workspaceInit(&temp)) {
        puts("LOAD_ENCRYPTED gagal: memori tidak cukup.");
        return false;
    }

    if (!loadEncryptedWorkspace(path, &temp, key)) {
        puts("LOAD_ENCRYPTED gagal: folder, kunci, atau data tidak valid.");
        workspaceDestroy(&temp);
        return false;
    }

    for (page = temp.pageStorage; page != NULL; page = page->next) {
        pageCount++;
    }

    for (pageBlocks = temp.pageBlocks;
         pageBlocks != NULL;
         pageBlocks = pageBlocks->next) {

        for (block = pageBlocks->blocks.first;
             block != NULL;
             block = block->next) {
            blockCount++;
        }
    }

    printf(
        "Konfigurasi berhasil dibaca: %d halaman, %d blok, %d tag.\n",
        pageCount,
        blockCount,
        tagCount(&temp.tags)
    );

    if (!promptConfirm("Ganti jurnal saat ini? (Y/N)")) {
        puts("LOAD_ENCRYPTED dibatalkan. Jurnal lama tetap digunakan.");
        workspaceDestroy(&temp);
        return false;
    }

    old = *workspace;
    *workspace = temp;
    workspace->dirty = false;
    workspaceDestroy(&old);

    printf("Jurnal terenkripsi berhasil dimuat dari %s.\n", path);
    return false;
}
