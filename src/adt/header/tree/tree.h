#ifndef TREE_H
#define TREE_H

#include "boolean.h"


struct Page;

typedef struct TreeNode {
    int pageId;
    struct Page *page;
    struct TreeNode *parent;
    struct TreeNode *firstChild;
    struct TreeNode *nextSibling;
} TreeNode;

typedef struct {
    TreeNode *root;
} Tree;


typedef void (*TreeVisitor)(TreeNode *node, int level, void *context);

/* Membentuk tree tanpa child */
boolean createTree(Tree *tree);

boolean isTreeEmpty(Tree tree);

/* Mengembalikan referensi node dengan pageId tersebut (null jika tidak ada) */
TreeNode *findNode(Tree tree, int pageId);

/* Menambahkan node sebagai child dari parentId sesuai urutan id */
boolean addNode(Tree *tree, int parentId, int pageId, struct Page *page);

/* Mengembalikan true jika pageId sama dengan rootId atau berada di subtree rootId*/
boolean isInSubtree(Tree tree, int rootId, int pageId);

/* Memindahkan node beserta seluruh subnodenya ke parent baru */
boolean moveNode(Tree *tree, int pageId, int newParentId);

/* Menghapus node beserta seluruh subnodenya */
boolean deleteNode(Tree *tree, int pageId);

/* Mengembalikan jumlah node pada subtree pageId (termasuk pageId sendiri) */
int subtreeSize(Tree tree, int pageId);

/*Mengembalikan kedalaman subtree terpanjang pageId */
int subtreeDepth(Tree tree, int pageId);

/* Mengembalikan jarak pageId dari root (root = 0), -1 jika tidak tersedia. */
int nodeLevel(Tree tree, int pageId);

/* Mengisi urutan id dari root menuju pageId ke path[0..hasil-1] (path[0] = 0) */
int treePath(Tree tree, int pageId, int path[], int capacity);

/* Menelusuri subtree pageId secara preorder rekursif */
boolean preorderTree(Tree tree, int pageId, TreeVisitor visit, void *context);

/* Membebaskan seluruh node termasuk root */
void clearTree(Tree *tree);

#endif