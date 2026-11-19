#ifndef JOURNAL_H
#define JOURNAL_H

#include "boolean.h"
#include "adt/header/sederhana/id.h"
#include "adt/header/sederhana/idcounter.h"
#include "adt/header/sederhana/page.h"
#include "adt/header/tree/tree.h"
#include "adt/header/graph/graph.h"
#include "adt/header/multilist/multilist.h"

typedef struct {
    IDCounter counter;
    Tree pages;
    Graph links;
    Multilist pageTags;
    boolean dirty;
} Journal;

typedef enum {
    JOURNAL_OK,
    JOURNAL_PARENT_NOT_FOUND,  
    JOURNAL_ID_TAKEN,          
    JOURNAL_INVALID_TITLE,     
    JOURNAL_ID_EXHAUSTED,      
    JOURNAL_NO_MEMORY          
} JournalStatus;

/* Membentuk jurnal kosong: counter 1,1,1,1 (hanya ada P0) */
boolean createJournal(Journal *j);

/* membebaskan seluruh halaman, blok, node tree, graph,dan multilist*/
void clearJournal(Journal *j);

/* Mengembalikan page dengan ID tersebut*/
Page *journalFindPage(const Journal *j, ID pageId);

/* Mengembalikan true jika id adalah P0 atau halaman yang ada */
boolean journalIsValidParent(const Journal *j, ID id);

/* Menyisipkan halaman dengan ID yang sudah ditentukan  */
JournalStatus journalInsertPage(Journal *j, ID pageId, ID parentId, const char *title);

/* PAGEADD: membuat halaman baru dengan ID dari counter */
JournalStatus journalAddPage(Journal *j, ID parentId, const char *title, ID *newId);

const char *journalTagName(const Journal *j, ID tagId);

#endif
