#ifndef TAGFITUR_H
#define TAGFITUR_H

#include "boolean.h"
#include "adt/header/sederhana/id.h"
#include "adt/header/sederhana/idcounter.h"
#include "adt/header/sederhana/tag.h"
#include "adt/header/multilist/multilist.h"
#include "adt/header/tree/tree.h"

/* Katalog tag, selalu terurut menaik menurut nama (compareTagName).
   Nama dan ID tag unik. Setiap tag di katalog punya header tag di relations */
typedef struct {
    Tag *items;
    int count;
    int capacity;
} TagCatalog;

/* Kepemilikan memori: TagState memiliki array katalog dan seluruh node
   multilist. Jangan menyalin struct yang sudah berisi data, dan panggil
   clearTagState sebelum variabelnya keluar dari cakupan */
typedef struct {
    TagCatalog catalog;
    Multilist relations;
} TagState;

typedef enum {
    TAG_OK,
    TAG_NAME_INVALID,
    TAG_NAME_EXISTS,
    TAG_ID_INVALID,
    TAG_ID_EXISTS,
    TAG_NOT_FOUND,
    TAG_PAGE_NOT_FOUND,
    TAG_ALREADY_ATTACHED,
    TAG_NOT_ATTACHED,
    TAG_COUNTER_FULL,
    TAG_ALLOC_FAILED
} TagStatus;

/* Prekondisi: s tidak NULL dan belum berisi data */
void createTagState(TagState *s);

/* Membebaskan katalog dan seluruh relasi. Aman dipanggil berulang */
void clearTagState(TagState *s);

int tagCount(const TagState *s);

/* Prekondisi: 0 <= i < tagCount(s). Urutan indeks mengikuti urutan nama */
const Tag *getTagAt(const TagState *s, int i);

/* Mengembalikan NULL jika tidak ditemukan */
const Tag *findTagById(const TagState *s, ID tagId);

const Tag *findTagByName(const TagState *s, const char *name);

/* Mengembalikan true jika pageId berprefix 'P', angkanya >= 1, dan
   halamannya ada di pages */
boolean isPageAvailable(const Tree *pages, ID pageId);

/* Mengembalikan judul halaman, atau NULL jika halaman tidak ada */
const char *getPageTitleById(const Tree *pages, ID pageId);

/* TAGADD. Jika berhasil, *newId berisi ID tag baru dan counter tag naik.
   Jika gagal, state dan counter tidak berubah */
TagStatus addTag(TagState *s, IDCounter *counter, const char *name, ID *newId);

/* Memasukkan tag dengan ID yang sudah ditentukan (untuk LOAD).
   Pemeriksaan terhadap counter adalah tugas modul LOAD */
TagStatus restoreTag(TagState *s, ID tagId, const char *name);

/* TAGDELETE. Tag dihapus dari katalog beserta seluruh relasinya.
   Halaman pemakainya tidak terhapus */
TagStatus deleteTag(TagState *s, ID tagId);

/* TAG. Pasangan yang sama ditolak dengan TAG_ALREADY_ATTACHED */
TagStatus attachTag(TagState *s, const Tree *pages, ID pageId, ID tagId);

/* UNTAG */
TagStatus detachTag(TagState *s, const Tree *pages, ID pageId, ID tagId);

/* Melepas seluruh tag dari pageId. Dipanggil PAGEDELETE untuk setiap
   halaman yang terhapus. Tidak melakukan apa pun jika halaman tidak bertag */
void removePageTags(TagState *s, ID pageId);

/* Jumlah halaman yang memakai tagId */
int countPagesOfTag(const TagState *s, ID tagId);

#endif
