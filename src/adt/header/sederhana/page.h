#ifndef PAGE_H
#define PAGE_H

#include "adt/header/sederhana/id.h"
#include "adt/header/sederhana/string.h"

typedef struct Page {
    ID pageId;
    ID parentId;
    char title[MAX_LEN + 1];
} Page;

/* Prekondisi: title tidak NULL, berakhir dengan '\0' */
/* Mengembalikan true jika title tidak kosong, bukan hanya karakter blank,
   panjangnya <= MAX_LEN, dan tidak berisi '\n' */
boolean isTitleValid(const char *title);

/* Prekondisi: title dan hasil tidak NULL, title berakhir dengan '\0' */
/* Mengembalikan true dan mengisi *hasil jika: judul valid,
   pageId berprefix 'P' dan angkanya >= 1 (bukan P0),
   parentId berprefix 'P' dan angkanya >= 0 (P0 boleh).
   Mengembalikan false jika tidak, *hasil tidak diubah */
boolean createPage(ID pageId, ID parentId, const char *title, Page *hasil);

/* Prekondisi: p dan title tidak NULL, title berakhir dengan '\0' */
/* Mengembalikan true dan mengganti judul jika title valid.
   Mengembalikan false jika tidak valid, judul lama tidak berubah */
boolean setPageTitle(Page *p, const char *title);

/* Prekondisi: p tidak NULL */
/* Mengembalikan true dan mengganti parent jika parentBaru berprefix 'P',
   angkanya >= 0, dan tidak sama dengan pageId milik p.
   Mengembalikan false jika tidak, parent lama tidak berubah.
   Cek parent ada dan cek siklus bukan tugas ADT ini */
boolean setPageParent(Page *p, ID parentBaru);

/* Selektor */
ID getPageId(const Page *p);

ID getParentId(const Page *p);

/* Mengembalikan pointer ke buffer internal, tidak disalin.
   Pointer valid selama p hidup, dan isinya berubah jika setPageTitle dipanggil */
const char *getPageTitle(const Page *p);

#endif