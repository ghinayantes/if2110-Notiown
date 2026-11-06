#include "adt/header/sederhana/page.h"

#include <stdio.h>

boolean isTitleValid(const char *title) {
    return !isstrblank(title) && strlength(title) <= MAX_LEN && !strhasnewline(title);
}

boolean createPage(ID pageId, ID parentId, const char *title, Page *hasil) {
    Page temp;
    if (!isTitleValid(title)) {
        return false;
    }
    if (pageId.prefix != 'P' || pageId.angka < 1) {
        return false;
    }
    if (parentId.prefix != 'P' || parentId.angka < 0) {
        return false;
    }
    if (strcopy(temp.title, title) == NULL) {
        return false;
    }
    temp.pageId = pageId;
    temp.parentId = parentId;
    *hasil = temp;
    return true;
}

boolean setPageTitle(Page *p, const char *title) {
    if (!isTitleValid(title)) {
        return false;
    }
    return strcopy(p->title, title) != NULL;
}

boolean setPageParent(Page *p, ID parentBaru) {
    if (parentBaru.prefix != 'P' || parentBaru.angka < 0) {
        return false;
    }
    if (isEqualID(parentBaru, p->pageId)) {
        return false;
    }
    p->parentId = parentBaru;
    return true;
}

ID getPageId(const Page *p) {
    return p->pageId;
}

ID getParentId(const Page *p) {
    return p->parentId;
}

const char *getPageTitle(const Page *p) {
    return p->title;
}