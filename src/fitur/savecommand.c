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
        printf("SAVE gagal. Folder atau file tujuan tidak dapat diproses.\n");
        return false;
    }

    printf("Jurnal berhasil disimpan ke %s.\n", path);
    return false;
}

boolean commandLoad(Workspace *workspace) {
    char path[MAX_CONFIG_PATH];
    Workspace temp;
    Workspace old;
    LoadStatus status;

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

    if (!loadWorkspaceFromFolderDetailed(path, &temp, &status)) {
        switch (status) {
            case LOAD_INCOMPLETE_CONFIG:
                printf("LOAD gagal: folder atau file konfigurasi tidak lengkap.\n");
                break;
            case LOAD_MEMORY_ERROR:
                printf("LOAD gagal: memori tidak cukup.\n");
                break;
            case LOAD_COUNTER_ERROR:
                printf("LOAD gagal: workspace.csv tidak valid.\n");
                break;
            case LOAD_PAGE_RELATION_ERROR:
                printf("LOAD gagal: relasi parent halaman pada pages.csv tidak valid.\n");
                break;
            case LOAD_PAGES_ERROR:
                printf("LOAD gagal: pages.csv tidak valid.\n");
                break;
            case LOAD_TAGS_ERROR:
                printf("LOAD gagal: tags.csv tidak valid.\n");
                break;
            case LOAD_BLOCKS_ERROR:
                printf("LOAD gagal: blocks.csv tidak valid.\n");
                break;
            case LOAD_LINKS_ERROR:
                printf("LOAD gagal: links.csv tidak valid.\n");
                break;
            case LOAD_PAGE_TAGS_ERROR:
                printf("LOAD gagal: page_tags.csv tidak valid.\n");
                break;
            default:
                printf("LOAD gagal: konfigurasi tidak dapat dimuat.\n");
                break;
        }

        workspaceDestroy(&temp);
        return false;
    }

    {
        const PageEntry *page;
        const PageBlocks *pageBlocks;
        const LinkedListNode *block;
        int pageCount = 0;
        int blockCount = 0;
        int tagTotal;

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

        tagTotal = tagCount(&temp.tags);

        printf("Konfigurasi berhasil dibaca: %d halaman, %d blok, %d tag.\n",
            pageCount, blockCount, tagTotal);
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
