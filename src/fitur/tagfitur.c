#include "fitur/header/tagfitur.h"

#include <stdlib.h>

#include "adt/header/sederhana/page.h"
#include "adt/header/sederhana/string.h"

void createTagState(TagState *s) {
    s->catalog.items = NULL;
    s->catalog.count = 0;
    s->catalog.capacity = 0;
    createMultilist(&s->relations);
}

void clearTagState(TagState *s) {
    free(s->catalog.items);
    s->catalog.items = NULL;
    s->catalog.count = 0;
    s->catalog.capacity = 0;
    clearMultilist(&s->relations);
}

int tagCount(const TagState *s) {
    return s->catalog.count;
}

const Tag *getTagAt(const TagState *s, int i) {
    return &s->catalog.items[i];
}

static int indexOfTagId(const TagState *s, ID tagId) {
    int i;
    for (i = 0; i < s->catalog.count; i++) {
        if (isEqualID(getTagId(&s->catalog.items[i]), tagId)) return i;
    }
    return -1;
}

const Tag *findTagById(const TagState *s, ID tagId) {
    int i = indexOfTagId(s, tagId);
    return (i < 0) ? NULL : &s->catalog.items[i];
}

const Tag *findTagByName(const TagState *s, const char *name) {
    int i;
    for (i = 0; i < s->catalog.count; i++) {
        if (strequal(getTagName(&s->catalog.items[i]), name)) return &s->catalog.items[i];
    }
    return NULL;
}

static const TreeNode *findPageNode(const Tree *pages, ID pageId) {
    if (pageId.prefix != 'P' || pageId.angka < 1) return NULL;
    return findNode(*pages, pageId.angka);
}

boolean isPageAvailable(const Tree *pages, ID pageId) {
    return findPageNode(pages, pageId) != NULL;
}

const char *getPageTitleById(const Tree *pages, ID pageId) {
    const TreeNode *node = findPageNode(pages, pageId);
    if (node == NULL || node->page == NULL) return NULL;
    return getPageTitle(node->page);
}

static boolean ensureCapacity(TagCatalog *c) {
    Tag *grown;
    int newCapacity;
    int i;
    if (c->count < c->capacity) return true;
    newCapacity = (c->capacity == 0) ? 8 : c->capacity * 2;
    grown = malloc((size_t)newCapacity * sizeof *grown);
    if (grown == NULL) return false;
    for (i = 0; i < c->count; i++) grown[i] = c->items[i];
    free(c->items);
    c->items = grown;
    c->capacity = newCapacity;
    return true;
}

/* Prekondisi: kapasitas cukup, nama dan ID belum ada */
static void insertSorted(TagCatalog *c, const Tag *t) {
    int i = c->count;
    while (i > 0 && compareTagName(&c->items[i - 1], t) > 0) {
        c->items[i] = c->items[i - 1];
        i--;
    }
    c->items[i] = *t;
    c->count++;
}

static TagStatus insertTag(TagState *s, ID tagId, const char *name) {
    Tag t;
    if (!isTagNameValid(name)) return TAG_NAME_INVALID;
    if (findTagByName(s, name) != NULL) return TAG_NAME_EXISTS;
    if (!createTag(tagId, name, &t)) return TAG_ID_INVALID;
    if (indexOfTagId(s, tagId) >= 0) return TAG_ID_EXISTS;
    if (!ensureCapacity(&s->catalog)) return TAG_ALLOC_FAILED;
    if (!addTagHeader(&s->relations, tagId)) return TAG_ALLOC_FAILED;
    insertSorted(&s->catalog, &t);
    return TAG_OK;
}

TagStatus addTag(TagState *s, IDCounter *counter, const char *name, ID *newId) {
    ID tagId;
    TagStatus status;
    if (!peekID(counter, 'T', &tagId)) return TAG_COUNTER_FULL;
    status = insertTag(s, tagId, name);
    if (status != TAG_OK) return status;
    if (!takeID(counter, 'T', &tagId)) {
        deleteTag(s, tagId);
        return TAG_COUNTER_FULL;
    }
    *newId = tagId;
    return TAG_OK;
}

TagStatus restoreTag(TagState *s, ID tagId, const char *name) {
    return insertTag(s, tagId, name);
}

TagStatus deleteTag(TagState *s, ID tagId) {
    int i = indexOfTagId(s, tagId);
    if (i < 0) return TAG_NOT_FOUND;
    deleteTagHeader(&s->relations, tagId);
    for (; i < s->catalog.count - 1; i++) {
        s->catalog.items[i] = s->catalog.items[i + 1];
    }
    s->catalog.count--;
    return TAG_OK;
}

TagStatus attachTag(TagState *s, const Tree *pages, ID pageId, ID tagId) {
    boolean newHeader;
    if (!isPageAvailable(pages, pageId)) return TAG_PAGE_NOT_FOUND;
    if (findTagById(s, tagId) == NULL) return TAG_NOT_FOUND;
    if (hasRelation(&s->relations, pageId, tagId)) return TAG_ALREADY_ATTACHED;
    newHeader = (findPageHeader(&s->relations, pageId) == NULL);
    if (newHeader && !addPageHeader(&s->relations, pageId)) return TAG_ALLOC_FAILED;
    if (!addRelation(&s->relations, pageId, tagId)) {
        if (newHeader) deletePageHeader(&s->relations, pageId);
        return TAG_ALLOC_FAILED;
    }
    return TAG_OK;
}

TagStatus detachTag(TagState *s, const Tree *pages, ID pageId, ID tagId) {
    if (!isPageAvailable(pages, pageId)) return TAG_PAGE_NOT_FOUND;
    if (findTagById(s, tagId) == NULL) return TAG_NOT_FOUND;
    if (!deleteRelation(&s->relations, pageId, tagId)) return TAG_NOT_ATTACHED;
    return TAG_OK;
}

void removePageTags(TagState *s, ID pageId) {
    deletePageHeader(&s->relations, pageId);
}

int countPagesOfTag(const TagState *s, ID tagId) {
    return countTagPages(&s->relations, tagId);
}
