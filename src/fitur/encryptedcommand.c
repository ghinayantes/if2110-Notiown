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
        switch (getB06Error()) {
            case B06_FOLDER_ERROR:
                puts("SAVE_ENCRYPTED gagal: folder tujuan tidak dapat dibuat atau path terlalu panjang.");
                break;
            case B06_FILE_WRITE_ERROR:
                puts("SAVE_ENCRYPTED gagal: file terenkripsi tidak dapat ditulis.");
                break;
            case B06_MEMORY_ERROR:
                puts("SAVE_ENCRYPTED gagal: memori tidak cukup.");
                break;
            case B06_SERIALIZE_ERROR:
                puts("SAVE_ENCRYPTED gagal: data jurnal tidak dapat diserialisasi.");
                break;
            case B06_RANDOM_ERROR:
                puts("SAVE_ENCRYPTED gagal: gagal menghasilkan nonce.");
                break;
            case B06_ENCRYPT_ERROR:
                puts("SAVE_ENCRYPTED gagal: proses enkripsi gagal.");
                break;
            default:
                puts("SAVE_ENCRYPTED gagal: input atau konfigurasi tidak valid.");
                break;
        }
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
        switch (getB06Error()) {
            case B06_FILE_MISSING:
                puts("LOAD_ENCRYPTED gagal: file konfigurasi terenkripsi tidak lengkap.");
                break;
            case B06_FILE_READ_ERROR:
                puts("LOAD_ENCRYPTED gagal: file terenkripsi tidak dapat dibaca.");
                break;
            case B06_FILE_FORMAT_ERROR:
                puts("LOAD_ENCRYPTED gagal: format file terenkripsi tidak valid.");
                break;
            case B06_KEY_OR_CORRUPT:
                puts("LOAD_ENCRYPTED gagal: kunci salah atau data rusak.");
                break;
            case B06_CSV_ERROR:
                puts("LOAD_ENCRYPTED gagal: data hasil dekripsi tidak valid.");
                break;
            case B06_MEMORY_ERROR:
                puts("LOAD_ENCRYPTED gagal: memori tidak cukup.");
                break;
            default:
                puts("LOAD_ENCRYPTED gagal: konfigurasi tidak dapat dimuat.");
                break;
        }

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
