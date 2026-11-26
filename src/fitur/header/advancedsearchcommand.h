#ifndef ADVANCEDSEARCHCOMMAND_H
#define ADVANCEDSEARCHCOMMAND_H

#include "fitur/header/workspace.h"

typedef struct TrieValue {
    const void *item;
    struct TrieValue *next;
} TrieValue;

typedef struct TrieNode {
    unsigned char character;
    struct TrieNode *children;
    struct TrieNode *nextSibling;
    TrieValue *values;
} TrieNode;

typedef enum {
    SEARCH_PAGE,
    SEARCH_TAG
} SearchKind;

/* SEARCH_PAGE menampilkan halaman dengan judul yang diawali prefix input,
   tanpa membedakan kapitalisasi. Pencarian memakai data Workspace terbaru
   dan tidak mengubah Workspace. */
boolean commandSearchPage(Workspace *workspace);

/* SEARCH_TAG menampilkan tag dengan nama yang diawali prefix input,
   tanpa membedakan kapitalisasi. Pencarian memakai data Workspace terbaru
   dan tidak mengubah Workspace. */
boolean commandSearchTag(Workspace *workspace);

#endif
