#include "adt/header/mesin/mesinkarakter.h"
#include "adt/header/sederhana/string.h"
#include "fitur/header/keywordcommand.h"
#include "io/header/input.h"
#include <stdlib.h>
#include <stdio.h>

static boolean isAsciiLetterOrDigit(unsigned char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9');
}

static char toLowerAscii(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + ('a' - 'A'));
    return (char)c;
}

static boolean addKeyword(KeywordContext *ctx, const char *word) {
    int i;

    for (i = 0; i < ctx->wordCount; i++) {
        if (strcomp(ctx->entries[i].word, word) == 0) {
            ctx->entries[i].count++;
            return true;
        }
    }

    if (ctx->wordCount == ctx->capacity) {
        int newCapacity = ctx->capacity == 0 ? 16 : ctx->capacity * 2;
        KeywordEntry *newEntries = malloc((size_t)newCapacity * sizeof *newEntries);
        if (newEntries == NULL) {
            ctx->allocationFailed = true;
            return false;
        }
        for (i = 0; i < ctx->wordCount; i++) newEntries[i] = ctx->entries[i];
        free(ctx->entries);
        ctx->entries = newEntries;
        ctx->capacity = newCapacity;
    }

    strcopy(ctx->entries[ctx->wordCount].word, word);
    ctx->entries[ctx->wordCount].count = 1;
    ctx->wordCount++;
    return true;
}

static boolean countWords(KeywordContext *ctx, const char *text) {
    char word[MAX_LEN + 1];
    int length = 0;

    while (*text != '\0') {
        unsigned char c = (unsigned char)*text++;
        if (isAsciiLetterOrDigit(c)) {
            if (length < MAX_LEN) {
                word[length++] = toLowerAscii(c);
            }
        } else if (length > 0) {
            word[length] = '\0';
            if (!addKeyword(ctx, word)) return false;
            length = 0;
        }
    }

    if (length > 0) {
        word[length] = '\0';
        return addKeyword(ctx, word);
    }
    return true;
}

static boolean readKeywordPageID(const char *prompt, ID *pageId) {
    char buf[MAX_LEN + 1];
    
    if(!promptWord(prompt, buf) || currentChar != MARK || !parseIDPrefix(buf, 'P', pageId)) {
        puts("ID halaman tidak valid (contoh: P1) dan harus diakhiri ';'.");
        return false;
    }
    return true; 
}

static boolean readKeywordJumlahKata(const char *prompt, int *jumlah) {
    char buf[MAX_LEN + 1];
    int value;

    if (!promptWord(prompt, buf) || currentChar != MARK || !strtoint(buf, &value)) {
        puts("Jumlah kata harus berupa bilangan positif dan diakhiri ';'.");
        return false;
    }
    
    if (value <= 0) {
        puts("Jumlah kata harus lebih dari 0.");
        return false;
    }

    *jumlah = value;
    return true;
}

static void visitKeywordPage(TreeNode *node, int level, void *context) {
    KeywordContext *ctx = context;
    PageBlocks *pageBlocks = ctx ->workspace->pageBlocks;
    LinkedListNode *blockNode;
    const char *title = getPageTitle(node->page);

    (void)level;

    if (ctx->allocationFailed) return;
    countWords(ctx, title);
    if (ctx->allocationFailed) return;

    while(pageBlocks != NULL && pageBlocks->pageId != node->pageId) {
        pageBlocks = pageBlocks->next;
    }

    if(pageBlocks == NULL) return;

    blockNode = pageBlocks->blocks.first;
    while(blockNode != NULL) {
        Block *block = blockNode->block;

        countWords(ctx, getBlockText(block));
        if (ctx->allocationFailed) return;

        blockNode = blockNode->next;
    }
}

static boolean keywordComesBefore(const KeywordEntry *a, const KeywordEntry *b) {
    if (a->count != b->count) return a->count > b->count;
    return strcomp(a->word, b->word) < 0;
}

static void sortKeywords(KeywordContext *ctx) {
    int i;

    for (i = 1; i < ctx->wordCount; i++) {
        KeywordEntry current = ctx->entries[i];
        int j = i;
        while (j > 0 && keywordComesBefore(&current, &ctx->entries[j - 1])) {
            ctx->entries[j] = ctx->entries[j - 1];
            j--;
        }
        ctx->entries[j] = current;
    }
}

boolean commandKeyword(Workspace *workspace) {
    ID pageID;
    int jumlah;
    int i;
    KeywordContext ctx = {workspace, NULL, 0, 0, false};
    TreeNode *root;
    TreeNode *child;

    if(!readKeywordPageID("Masukkan ID halaman:", &pageID)) return false;
    if(pageID.angka != 0 && findNode(workspace->pages, pageID.angka) == NULL) {
        printf("Halaman P%d tidak ditemukan.\n", pageID.angka);
        return false;
    }
    if(!readKeywordJumlahKata("Jumlah kata:", &jumlah)) return false;

    if(pageID.angka == 0) {
        root = findNode(workspace->pages, 0);
        child = root->firstChild;
        while (child != NULL && !ctx.allocationFailed) {
            preorderTree(workspace->pages, child->pageId, visitKeywordPage, &ctx);
            child = child->nextSibling;
        }
    } else {
        preorderTree(workspace->pages, pageID.angka, visitKeywordPage, &ctx);
    }

    if(ctx.allocationFailed) {
        puts("Analisis kata gagal: memori tidak cukup.");
        free(ctx.entries);
        return false;
    }

    sortKeywords(&ctx);
    if (ctx.wordCount == 0) {
        puts("Tidak ada kata untuk ditampilkan.");
    } else {
        int limit = jumlah < ctx.wordCount ? jumlah : ctx.wordCount;
        for (i = 0; i < limit; i++) {
            printf("%s - %d kemunculan\n", ctx.entries[i].word, ctx.entries[i].count);
        }
    }

    free(ctx.entries);
    return false;
}
