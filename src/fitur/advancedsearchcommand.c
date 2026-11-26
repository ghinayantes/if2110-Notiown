#include "fitur/header/advancedsearchcommand.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "io/header/input.h"

#include <stdio.h>
#include <stdlib.h>

static unsigned char normalizeCharacter(unsigned char character) {
    if (character >= 'A' && character <= 'Z') return (unsigned char)(character + ('a' - 'A'));
    return character;
}

static TrieNode *findOrCreateChild(TrieNode *parent, unsigned char character, boolean create) {
    TrieNode *child = parent->children;
    while(child != NULL && child->character != character) child = child->nextSibling;
    if(child == NULL && create) {
        child = malloc(sizeof *child);
        if (child != NULL) {
            child->character = character;
            child->children = NULL;
            child->nextSibling = parent->children;
            parent->children = child;
            child->values = NULL;
        }
    }
    return child;
}

static boolean trieInsert(TrieNode *root, const char *key, const void *item) {
    TrieNode *node = root;
    TrieValue *value;
    while(*key != '\0') {
        node = findOrCreateChild(node, normalizeCharacter((unsigned char)*key), true);
        if(node == NULL) return false;
        key++;
    }
    value = malloc(sizeof *value);
    if (value == NULL) return false;
    value->item = item;
    value->next = node->values;
    node->values = value;
    return true;
}

static void freeTrie(TrieNode *node) {
    while (node != NULL) {
        TrieNode *next = node->nextSibling;
        freeTrie(node->children);
        while (node->values != NULL) {
            TrieValue *value = node->values;
            node->values = value->next;
            free(value);
        }
        free(node);
        node = next;
    }
}

static void printTrieMatches(const TrieNode *node, SearchKind kind, int *count) {
    const TrieValue *value;
    const TrieNode *child;
    for (value = node->values; value != NULL; value = value->next) {
        if (kind == SEARCH_PAGE) {
            const Page *page = value->item;
            printf("[P%d] %s\n", getPageId(page).angka, getPageTitle(page));
        } else {
            const Tag *tag = value->item;
            printf("[T%d] %s\n", getTagId(tag).angka, getTagName(tag));
        }
        (*count)++;
    }
    for (child = node->children; child != NULL; child = child->nextSibling) {
        printTrieMatches(child, kind, count);
    }
}

static boolean runPrefixSearch(Workspace *workspace, SearchKind kind) {
    char prefix[MAX_LEN + 1];
    TrieNode *root, *node;
    int i, matches = 0;
    boolean ok = true;

    if (!promptText(kind == SEARCH_PAGE ? "Masukkan prefix judul:" : "Masukkan prefix tag:", prefix) || currentChar != MARK) {
        puts("Prefix tidak boleh kosong dan harus diakhiri ';'.");
        return false;
    }

    root = malloc(sizeof *root);
    if (root == NULL) {
        puts("Pencarian gagal: memori tidak cukup.");
        return false;
    }
    root->character = '\0';
    root->children = NULL;
    root->nextSibling = NULL;
    root->values = NULL;

    if (kind == SEARCH_PAGE) {
        for (PageEntry *entry = workspace->pageStorage; entry != NULL; entry = entry->next) {
            if (!trieInsert(root, getPageTitle(&entry->data), &entry->data)) {
                ok = false;
                break;
            }
        }
    } else {
        for (i = 0; i < tagCount(&workspace->tags); i++) {
            const Tag *tag = getTagAt(&workspace->tags, i);
            if (!trieInsert(root, getTagName(tag), tag)) {
                ok = false;
                break;
            }
        }
    }

    if (!ok) {
        puts("Pencarian gagal: memori tidak cukup.");
    } else {
        node = root;
        for (i = 0; prefix[i] != '\0' && node != NULL; i++) {
            node = findOrCreateChild(node, normalizeCharacter((unsigned char)prefix[i]), false);
        }
        if (node != NULL) printTrieMatches(node, kind, &matches);
        if (matches == 0) {
            printf("Tidak ada %s dengan prefix \"%s\".\n",
                   kind == SEARCH_PAGE ? "halaman" : "tag", prefix);
        }
    }

    freeTrie(root);
    return false;
}

boolean commandSearchPage(Workspace *workspace) {
    return runPrefixSearch(workspace, SEARCH_PAGE);
}

boolean commandSearchTag(Workspace *workspace) {
    return runPrefixSearch(workspace, SEARCH_TAG);
}
