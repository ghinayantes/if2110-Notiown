#include "adt/header/sederhana/tag.h"

#include <stdio.h>

static boolean isTagChar(char c) {
    return (c >= 'a' && c <= 'z')
        || (c >= '0' && c <= '9')
        || c == '_'
        || c == '-';
}

boolean isTagNameValid(const char *name) {
    int i;
    if (*name == '\0') {   /* dicek eksplisit: loop di bawah tidak jalan untuk "" */
        return false;
    }
    for (i = 0; name[i] != '\0'; i++) {
        if (!isTagChar(name[i])) {
            return false;
        }
    }
    return i <= MAX_LEN;
}

boolean createTag(ID tagId, const char *name, Tag *hasil) {
    Tag temp;
    if (tagId.prefix != 'T' || tagId.angka < 1) {
        return false;
    }
    if (!isTagNameValid(name)) {
        return false;
    }
    if (strcopy(temp.name, name) == NULL) {
        return false;
    }
    temp.tagId = tagId;
    *hasil = temp;
    return true;
}

int compareTagName(const Tag *a, const Tag *b) {
    return strcomp(a->name, b->name);
}

ID getTagId(const Tag *t) {
    return t->tagId;
}

const char *getTagName(const Tag *t) {
    return t->name;
}