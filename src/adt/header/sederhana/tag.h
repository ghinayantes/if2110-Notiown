#ifndef TAG_H
#define TAG_H

#include "adt/header/sederhana/id.h"
#include "adt/header/sederhana/string.h"

typedef struct {
    ID tagId;
    char name[MAX_LEN + 1];
} Tag;

/* Prekondisi: name tidak NULL, berakhir dengan '\0' */
/* Mengembalikan true jika name tidak kosong, panjangnya <= MAX_LEN, dan
   semua karakternya 'a'..'z', '0'..'9', '_', atau '-'.
   Huruf besar, spasi, tab, newline, tanda baca lain, dan karakter non-ASCII
   ditolak */
boolean isTagNameValid(const char *name);

/* Prekondisi: name dan hasil tidak NULL, name berakhir dengan '\0' */
/* Mengembalikan true dan mengisi *hasil jika: tagId berprefix 'T' dan angka >= 1,
   dan name valid (isTagNameValid). Nama disalin ke buffer internal.
   Mengembalikan false jika salah satu syarat tidak terpenuhi,
   *hasil tidak diubah */
boolean createTag(ID tagId, const char *name, Tag *hasil);

/* Prekondisi: a dan b tidak NULL */
/* Membandingkan nama a dan b secara leksikografis (urutan ASCII, bukan angka:
   "tag10" < "tag9"). Mengembalikan negatif jika nama a < nama b, 0 jika sama,
   positif jika nama a > nama b. ID tidak ikut dibandingkan */
int compareTagName(const Tag *a, const Tag *b);

/* Selektor */
/* Prekondisi untuk semua selektor: t tidak NULL */
ID getTagId(const Tag *t);

/* Mengembalikan pointer ke buffer internal, tidak disalin.
   Pointer valid selama t hidup. Salin dulu dengan strcopy kalau perlu disimpan */
const char *getTagName(const Tag *t);

#endif