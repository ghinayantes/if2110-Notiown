#include "adt/header/multilist/multilist.h"

#include <stdlib.h>

/* Mengecek apakah id berprefix tertentu dan angkanya >= 1 */
static boolean isValidId(ID id, char prefix) {
    return id.prefix == prefix && id.angka >= 1;
}

/* Mencari header halaman pageId di daftar terurut yang dimulai dari first */
static MultilistPage *searchPage(MultilistPage *first, ID pageId) {
    while (first != NULL && first->pageId.angka < pageId.angka) {
        first = first->next;
    }
    if (first != NULL && first->pageId.angka == pageId.angka) {
        return first;
    }
    return NULL;
}

/* Mencari header tag tagId di daftar terurut yang dimulai dari first */
static MultilistTag *searchTag(MultilistTag *first, ID tagId) {
    while (first != NULL && first->tagId.angka < tagId.angka) {
        first = first->next;
    }
    if (first != NULL && first->tagId.angka == tagId.angka) {
        return first;
    }
    return NULL;
}

/* Mencari relasi dengan tag tagId di rantai halaman milik ph */
static MultilistRelation *findRelationInPage(MultilistPage *ph, ID tagId) {
    MultilistRelation *r = ph->first;
    while (r != NULL && r->tagId.angka < tagId.angka) {
        r = r->nextInPage;
    }
    if (r != NULL && r->tagId.angka == tagId.angka) {
        return r;
    }
    return NULL;
}

/* Memutus rel dari rantai halaman milik ph, tanpa membebaskannya */
static void unlinkFromPageChain(MultilistPage *ph, MultilistRelation *rel) {
    MultilistRelation **link = &ph->first;
    while (*link != NULL && *link != rel) {
        link = &(*link)->nextInPage;
    }
    if (*link != NULL) {
        *link = rel->nextInPage;
    }
}

/* Memutus rel dari rantai tag milik th, tanpa membebaskannya */
static void unlinkFromTagChain(MultilistTag *th, MultilistRelation *rel) {
    MultilistRelation **link = &th->first;
    while (*link != NULL && *link != rel) {
        link = &(*link)->nextInTag;
    }
    if (*link != NULL) {
        *link = rel->nextInTag;
    }
}

void createMultilist(Multilist *m) {
    m->firstPage = NULL;
    m->firstTag = NULL;
}

boolean isMultilistEmpty(const Multilist *m) {
    return m->firstPage == NULL && m->firstTag == NULL;
}

boolean addPageHeader(Multilist *m, ID pageId) {
    MultilistPage **link;
    MultilistPage *node;
    if (!isValidId(pageId, 'P')) {
        return false;
    }
    link = &m->firstPage;
    while (*link != NULL && (*link)->pageId.angka < pageId.angka) {
        link = &(*link)->next;
    }
    if (*link != NULL && (*link)->pageId.angka == pageId.angka) {
        return false;
    }
    node = (MultilistPage *) malloc(sizeof(MultilistPage));
    if (node == NULL) {
        return false;
    }
    node->pageId = pageId;
    node->first = NULL;
    node->next = *link;
    *link = node;
    return true;
}

boolean addTagHeader(Multilist *m, ID tagId) {
    MultilistTag **link;
    MultilistTag *node;
    if (!isValidId(tagId, 'T')) {
        return false;
    }
    link = &m->firstTag;
    while (*link != NULL && (*link)->tagId.angka < tagId.angka) {
        link = &(*link)->next;
    }
    if (*link != NULL && (*link)->tagId.angka == tagId.angka) {
        return false;
    }
    node = (MultilistTag *) malloc(sizeof(MultilistTag));
    if (node == NULL) {
        return false;
    }
    node->tagId = tagId;
    node->first = NULL;
    node->next = *link;
    *link = node;
    return true;
}

const MultilistPage *findPageHeader(const Multilist *m, ID pageId) {
    if (!isValidId(pageId, 'P')) {
        return NULL;
    }
    return searchPage(m->firstPage, pageId);
}

const MultilistTag *findTagHeader(const Multilist *m, ID tagId) {
    if (!isValidId(tagId, 'T')) {
        return NULL;
    }
    return searchTag(m->firstTag, tagId);
}

boolean hasRelation(const Multilist *m, ID pageId, ID tagId) {
    MultilistPage *ph;
    if (!isValidId(pageId, 'P') || !isValidId(tagId, 'T')) {
        return false;
    }
    ph = searchPage(m->firstPage, pageId);
    return ph != NULL && findRelationInPage(ph, tagId) != NULL;
}

boolean addRelation(Multilist *m, ID pageId, ID tagId) {
    MultilistPage *ph;
    MultilistTag *th;
    MultilistRelation **linkPage;
    MultilistRelation **linkTag;
    MultilistRelation *rel;
    if (!isValidId(pageId, 'P') || !isValidId(tagId, 'T')) {
        return false;
    }
    ph = searchPage(m->firstPage, pageId);
    th = searchTag(m->firstTag, tagId);
    if (ph == NULL || th == NULL) {
        return false;
    }
    linkPage = &ph->first;
    while (*linkPage != NULL && (*linkPage)->tagId.angka < tagId.angka) {
        linkPage = &(*linkPage)->nextInPage;
    }
    if (*linkPage != NULL && (*linkPage)->tagId.angka == tagId.angka) {
        return false;
    }
    linkTag = &th->first;
    while (*linkTag != NULL && (*linkTag)->pageId.angka < pageId.angka) {
        linkTag = &(*linkTag)->nextInTag;
    }
    rel = (MultilistRelation *) malloc(sizeof(MultilistRelation));
    if (rel == NULL) {
        return false;
    }
    rel->pageId = pageId;
    rel->tagId = tagId;
    rel->nextInPage = *linkPage;
    rel->nextInTag = *linkTag;
    *linkPage = rel;     /* rantai baru disentuh setelah malloc berhasil */
    *linkTag = rel;
    return true;
}

boolean deleteRelation(Multilist *m, ID pageId, ID tagId) {
    MultilistPage *ph;
    MultilistTag *th;
    MultilistRelation *rel;
    if (!isValidId(pageId, 'P') || !isValidId(tagId, 'T')) {
        return false;
    }
    ph = searchPage(m->firstPage, pageId);
    th = searchTag(m->firstTag, tagId);
    if (ph == NULL || th == NULL) {
        return false;
    }
    rel = findRelationInPage(ph, tagId);
    if (rel == NULL) {
        return false;
    }
    unlinkFromPageChain(ph, rel);
    unlinkFromTagChain(th, rel);
    free(rel);
    return true;
}

boolean deletePageHeader(Multilist *m, ID pageId) {
    MultilistPage **link;
    MultilistPage *ph;
    MultilistTag *th;
    MultilistRelation *rel;
    MultilistRelation *next;
    if (!isValidId(pageId, 'P')) {
        return false;
    }
    link = &m->firstPage;
    while (*link != NULL && (*link)->pageId.angka < pageId.angka) {
        link = &(*link)->next;
    }
    if (*link == NULL || (*link)->pageId.angka != pageId.angka) {
        return false;
    }
    ph = *link;
    rel = ph->first;
    while (rel != NULL) {
        next = rel->nextInPage;      /* disimpan sebelum free */
        th = searchTag(m->firstTag, rel->tagId);
        if (th != NULL) {
            unlinkFromTagChain(th, rel);
        }
        free(rel);
        rel = next;
    }
    *link = ph->next;
    free(ph);
    return true;
}

boolean deleteTagHeader(Multilist *m, ID tagId) {
    MultilistTag **link;
    MultilistTag *th;
    MultilistPage *ph;
    MultilistRelation *rel;
    MultilistRelation *next;
    if (!isValidId(tagId, 'T')) {
        return false;
    }
    link = &m->firstTag;
    while (*link != NULL && (*link)->tagId.angka < tagId.angka) {
        link = &(*link)->next;
    }
    if (*link == NULL || (*link)->tagId.angka != tagId.angka) {
        return false;
    }
    th = *link;
    rel = th->first;
    while (rel != NULL) {
        next = rel->nextInTag;       /* disimpan sebelum free */
        ph = searchPage(m->firstPage, rel->pageId);
        if (ph != NULL) {
            unlinkFromPageChain(ph, rel);
        }
        free(rel);
        rel = next;
    }
    *link = th->next;
    free(th);
    return true;
}

int countTagPages(const Multilist *m, ID tagId) {
    MultilistTag *th;
    MultilistRelation *rel;
    int count = 0;
    if (!isValidId(tagId, 'T')) {
        return 0;
    }
    th = searchTag(m->firstTag, tagId);
    if (th == NULL) {
        return 0;
    }
    for (rel = th->first; rel != NULL; rel = rel->nextInTag) {
        count++;
    }
    return count;
}

void clearMultilist(Multilist *m) {
    MultilistPage *ph;
    MultilistPage *phNext;
    MultilistTag *th;
    MultilistTag *thNext;
    MultilistRelation *rel;
    MultilistRelation *relNext;
    /* Relasi dibebaskan hanya lewat rantai halaman. Lewat rantai tag juga
       akan membebaskan node yang sama dua kali */
    ph = m->firstPage;
    while (ph != NULL) {
        rel = ph->first;
        while (rel != NULL) {
            relNext = rel->nextInPage;
            free(rel);
            rel = relNext;
        }
        phNext = ph->next;
        free(ph);
        ph = phNext;
    }
    /* Header tag tidak boleh dibaca first-nya, relasinya sudah dibebaskan */
    th = m->firstTag;
    while (th != NULL) {
        thNext = th->next;
        free(th);
        th = thNext;
    }
    m->firstPage = NULL;
    m->firstTag = NULL;
}

const MultilistPage *getFirstPageHeader(const Multilist *m) {
    return m->firstPage;
}

const MultilistTag *getFirstTagHeader(const Multilist *m) {
    return m->firstTag;
}

const MultilistPage *getNextPageHeader(const MultilistPage *h) {
    return h->next;
}

const MultilistTag *getNextTagHeader(const MultilistTag *h) {
    return h->next;
}

ID getPageHeaderId(const MultilistPage *h) {
    return h->pageId;
}

ID getTagHeaderId(const MultilistTag *h) {
    return h->tagId;
}

const MultilistRelation *getFirstRelationOfPage(const MultilistPage *h) {
    return h->first;
}

const MultilistRelation *getFirstRelationOfTag(const MultilistTag *h) {
    return h->first;
}

const MultilistRelation *getNextRelationInPage(const MultilistRelation *r) {
    return r->nextInPage;
}

const MultilistRelation *getNextRelationInTag(const MultilistRelation *r) {
    return r->nextInTag;
}

ID getRelationPageId(const MultilistRelation *r) {
    return r->pageId;
}

ID getRelationTagId(const MultilistRelation *r) {
    return r->tagId;
}