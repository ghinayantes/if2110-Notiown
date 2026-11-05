#include "adt/header/sederhana/idcounter.h"
#include "adt/header/sederhana/string.h"

#include <stdio.h>

/* Mengembalikan pointer ke counter sesuai prefix, NULL jika prefix tidak dikenal */
static const int *counterOf(const IDCounter *c, char prefix) {
    switch (prefix) {
        case 'P': return &c->nextPage;
        case 'B': return &c->nextBlock;
        case 'T': return &c->nextTag;
        default:  return NULL;
    }
}

void resetCounter(IDCounter *c) {
    c->schemaVersion = SCHEMA_VERSION;
    c->nextPage = 1;
    c->nextBlock = 1;
    c->nextTag = 1;
}

boolean createCounter(int schema, int nextPage, int nextBlock, int nextTag, IDCounter *hasil) {
    if (schema != SCHEMA_VERSION) {
        return false;
    }
    if (nextPage < 1 || nextBlock < 1 || nextTag < 1) {
        return false;
    }
    hasil->schemaVersion = schema;
    hasil->nextPage = nextPage;
    hasil->nextBlock = nextBlock;
    hasil->nextTag = nextTag;
    return true;
}

boolean peekID(const IDCounter *c, char prefix, ID *hasil) {
    const int *p = counterOf(c, prefix);
    if (p == NULL) {
        return false;
    }
    *hasil = createID(prefix, *p);
    return true;
}

boolean takeID(IDCounter *c, char prefix, ID *hasil) {
    int *p = (int *) counterOf(c, prefix); 
    if (p == NULL) {
        return false;
    }
    if (*p >= MAX_INT) {     
        return false;
    }
    *hasil = createID(prefix, *p);
    (*p)++;
    return true;
}

boolean isIDBelowCounter(const IDCounter *c, ID id) {
    const int *p = counterOf(c, id.prefix);
    if (p == NULL) {
        return false;
    }
    return id.angka >= 1 && id.angka < *p;
}

int getSchemaVersion(const IDCounter *c) {
    return c->schemaVersion;
}

int getNextPage(const IDCounter *c) {
    return c->nextPage;
}

int getNextBlock(const IDCounter *c) {
    return c->nextBlock;
}

int getNextTag(const IDCounter *c) {
    return c->nextTag;
}