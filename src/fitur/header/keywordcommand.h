#ifndef KEYWORDCOMMAND_H
#define KEYWORDCOMMAND_H

#include "fitur/header/workspace.h"

typedef struct {
    char word[MAX_LEN + 1];
    int count;
} KeywordEntry;

typedef struct {
    Workspace *workspace;
    KeywordEntry *entries;
    int wordCount;
    int capacity;
    boolean allocationFailed;
} KeywordContext;

/* Menampilkan kata yang paling sering muncul dalam judul 
   dan teks blok pada halaman beserta subhalamannya. 
   Pengguna memilih halaman (P0 untuk seluruh jurnal) serta jumlah kata yang ditampilkan.
   Kata merupakan rangkaian huruf A–Z/a–z atau digit 0–9, tanpa membedakan kapitalisasi.
   Diurutkan menurut frekuensi menurun. */
boolean commandKeyword(Workspace *workspace);

#endif
