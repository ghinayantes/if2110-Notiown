#include "adt/header/tree/tree.h"

#include <stdio.h>
#include <stdlib.h>

TreeNode *findInSubtree(TreeNode *node, int pageId) {
    TreeNode *child;
    TreeNode *found;

    if(node == NULL) {
        return NULL;
    }
    if(node->pageId == pageId) {
        return node;
    }

    child = node->firstChild;
    while(child != NULL) {
        found = findInSubtree(child, pageId);
        if(found != NULL) {
            return found;
        }
        child = child->nextSibling;
    }
    return NULL;
}

void insertChild(TreeNode *parent, TreeNode *node) {
    TreeNode **link = &parent->firstChild;

    while(*link != NULL && (*link)->pageId < node->pageId) {
        link = &(*link)->nextSibling;
    }
    node->nextSibling = *link;
    node->parent = parent;
    *link = node;
}

void detachChild(TreeNode *node) {
    TreeNode **link = &node->parent->firstChild;

    while(*link != NULL && *link != node) {
        link = &(*link)->nextSibling;
    }
    if(*link == node) {
        *link = node->nextSibling;
    }
    node->nextSibling = NULL;
    node->parent = NULL;
}

void freeSubtree(TreeNode *node) {
    TreeNode *child;
    TreeNode *next;

    if (node == NULL) {
        return;
    }
    child = node->firstChild;
    while (child != NULL) {
        next = child->nextSibling;
        freeSubtree(child);
        child = next;
    }
    free(node);
}

int countSubtree(const TreeNode *node) {
    const TreeNode *child;
    int total = (node->pageId == 0) ? 0 : 1;

    child = node->firstChild;
    while (child != NULL) {
        total += countSubtree(child);
        child = child->nextSibling;
    }
    return total;
}

int depthSubtree(const TreeNode *node) {
    const TreeNode *child;
    int maxDepth = 0;
    int depth;

    child = node->firstChild;
    while (child != NULL) {
        depth = 1 + depthSubtree(child);
        if (depth > maxDepth) {
            maxDepth = depth;
        }
        child = child->nextSibling;
    }
    return maxDepth;
}

void preorderNode(TreeNode *node, int level, TreeVisitor visit, void *context) {
    TreeNode *child;

    visit(node, level, context);
    child = node->firstChild;
    while (child != NULL) {
        preorderNode(child, level + 1, visit, context);
        child = child->nextSibling;
    }
}

boolean createTree(Tree *tree) {
    TreeNode *root = malloc(sizeof *root);

    tree->root = root;
    if (root == NULL) {
        return false;
    }
    root->pageId = 0;
    root->page = NULL;
    root->parent = NULL;
    root->firstChild = NULL;
    root->nextSibling = NULL;
    return true;
}

boolean isTreeEmpty(Tree tree) {
    return tree.root == NULL || tree.root->firstChild == NULL;
}

TreeNode *findNode(Tree tree, int pageId) {
    if (pageId < 0) {
        return NULL;
    }
    return findInSubtree(tree.root, pageId);
}

boolean addNode(Tree *tree, int parentId, int pageId, struct Page *page) {
    TreeNode *parent;
    TreeNode *node;
    if (pageId < 1 || findNode(*tree, pageId) != NULL) {
        return false;
    }
    parent = findNode(*tree, parentId);
    if (parent == NULL) {
        return false;
    }

    node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }
    node->pageId = pageId;
    node->page = page;
    node->firstChild = NULL;
    insertChild(parent, node);
    return true;
}

boolean isInSubtree(Tree tree, int rootId, int pageId) {
    TreeNode *subRoot = findNode(tree, rootId);

    if (subRoot == NULL || pageId < 0) {
        return false;
    }
    return findInSubtree(subRoot, pageId) != NULL;
}

boolean moveNode(Tree *tree, int pageId, int newParentId) {
    TreeNode *node;
    TreeNode *newParent;

    if (pageId < 1) {
        return false;
    }
    node = findNode(*tree, pageId);
    newParent = findNode(*tree, newParentId);
    if (node == NULL || newParent == NULL) {
        return false;
    }

    if (findInSubtree(node, newParentId) != NULL) {
        return false;
    }
    if (node->parent == newParent) {
        return true;
    }

    detachChild(node);
    insertChild(newParent, node);
    return true;
}

boolean deleteNode(Tree *tree, int pageId) {
    TreeNode *node;

    if (pageId < 1) {
        return false;
    }
    node = findNode(*tree, pageId);
    if (node == NULL) {
        return false;
    }

    detachChild(node);
    freeSubtree(node);
    return true;
}

int subtreeSize(Tree tree, int pageId) {
    TreeNode *node = findNode(tree, pageId);

    if (node == NULL) {
        return -1;
    }
    return countSubtree(node);
}

int subtreeDepth(Tree tree, int pageId) {
    TreeNode *node = findNode(tree, pageId);

    if (node == NULL) {
        return -1;
    }
    return depthSubtree(node);
}

int nodeLevel(Tree tree, int pageId) {
    const TreeNode *node = findNode(tree, pageId);
    int level = 0;

    if (node == NULL) {
        return -1;
    }
    while (node->parent != NULL) {
        level++;
        node = node->parent;
    }
    return level;
}

int treePath(Tree tree, int pageId, int path[], int capacity) {
    const TreeNode *node = findNode(tree, pageId);
    int length;
    int i;

    if (node == NULL || path == NULL) {
        return -1;
    }
    length = nodeLevel(tree, pageId) + 1;
    if (length > capacity) {
        return -1;
    }

    for (i = length - 1; i >= 0; i--) {
        path[i] = node->pageId;
        node = node->parent;
    }
    return length;
}

boolean preorderTree(Tree tree, int pageId, TreeVisitor visit, void *context) {
    TreeNode *node;

    if (visit == NULL) {
        return false;
    }
    node = findNode(tree, pageId);
    if (node == NULL) {
        return false;
    }
    preorderNode(node, 0, visit, context);
    return true;
}

void clearTree(Tree *tree) {
    freeSubtree(tree->root);
    tree->root = NULL;
}