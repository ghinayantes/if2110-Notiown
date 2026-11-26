#include "fitur/header/hierarchycommand.h"

#include <stdio.h>

#include "adt/header/mesin/mesinkarakter.h"
#include "adt/header/sederhana/page.h"
#include "adt/header/sederhana/string.h"
#include "io/header/input.h"

static boolean readHierarchyPageId(ID *id) {
    char buf[MAX_LEN + 1];

    if (!promptWord("Masukkan ID halaman:", buf) ||
        currentChar != MARK ||
        !parseIDPrefix(buf, 'P', id)) {
        printf("ID halaman tidak valid (contoh: P1) dan harus diakhiri ';'.\n");
        return false;
    }

    return true;
}

typedef struct {
    int baseLevel;
} TreePrintContext;

static void printTreeNode(TreeNode *node, int level, void *context) {
    TreePrintContext *ctx = context;
    int relativeLevel = level - ctx->baseLevel;
    int i;
    const char *title;

    for (i = 0; i < relativeLevel; i++) {
        printf("  ");
    }

    if (node->pageId == 0) {
        title = "Workspace";
    } else {
        title = getPageTitle(node->page);
    }

    printf("[P%d] %s\n", node->pageId, title);
}

boolean commandTree(Workspace *workspace) {
    ID id;
    TreePrintContext ctx;

    if (!readHierarchyPageId(&id)) {
        return false;
    }

    if (findNode(workspace->pages, id.angka) == NULL) {
        printf("Halaman P%d tidak ditemukan.\n", id.angka);
        return false;
    }

    ctx.baseLevel = 0;

    preorderTree(workspace->pages, id.angka, printTreeNode, &ctx);

    return false;
}

static void printPathRecursive(const TreeNode *node) {
    if (node->parent != NULL) {
        printPathRecursive(node->parent);
        printf(" / ");
    }

    if (node->pageId == 0) {
        printf("P0 Workspace");
    } else {
        printf("P%d %s", node->pageId, getPageTitle(node->page));
    }
}

boolean commandPath(Workspace *workspace) {
    ID id;
    TreeNode *node;

    if (!readHierarchyPageId(&id)) {
        return false;
    }

    node = findNode(workspace->pages, id.angka);

    if (node == NULL) {
        printf("Halaman P%d tidak ditemukan.\n", id.angka);
        return false;
    }

    printPathRecursive(node);
    printf("\n");

    return false;
}

typedef struct {
    const Workspace *workspace;
    int pageCount;
    int blockCount;
    int checklistCount;
    int checkedCount;
} PageStatsContext;

static void collectPageStats(TreeNode *node, int level, void *context) {
    PageStatsContext *stats = context;
    PageBlocks *pageBlocks;
    LinkedListNode *blockNode;
    Block *block;

    (void)level;

    if (node->pageId == 0) {
        return;
    }

    stats->pageCount++;

    pageBlocks = stats->workspace->pageBlocks;

    while (pageBlocks != NULL &&
           pageBlocks->pageId != node->pageId) {
        pageBlocks = pageBlocks->next;
    }

    if (pageBlocks == NULL) {
        return;
    }

    blockNode = pageBlocks->blocks.first;

    while (blockNode != NULL) {
        block = blockNode->block;

        stats->blockCount++;

        if (isCheckBlock(block)) {
            stats->checklistCount++;

            if (isBlockChecked(block)) {
                stats->checkedCount++;
            }
        }

        blockNode = blockNode->next;
    }
}

boolean commandPageStats(Workspace *workspace) {
    ID id;
    PageStatsContext stats;
    int depth;

    if (!readHierarchyPageId(&id)) {
        return false;
    }

    if (findNode(workspace->pages, id.angka) == NULL) {
        printf("Halaman P%d tidak ditemukan.\n", id.angka);
        return false;
    }

    stats.workspace = workspace;
    stats.pageCount = 0;
    stats.blockCount = 0;
    stats.checklistCount = 0;
    stats.checkedCount = 0;

    if (!preorderTree(workspace->pages, id.angka,
                      collectPageStats, &stats)) {
        printf("Statistik halaman gagal dihitung.\n");
        return false;
    }

    depth = subtreeDepth(workspace->pages, id.angka);

    printf("Halaman: %d\n", stats.pageCount);
    printf("Blok: %d\n", stats.blockCount);
    printf("Checklist: %d; selesai: %d\n",
           stats.checklistCount, stats.checkedCount);
    printf("Kedalaman: %d\n", depth);

    return false;
}
