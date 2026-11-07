#ifndef MULTILIST_H
#define MULTILIST_H

#include "adt/header/sederhana/id.h"

/* Satu relasi halaman-tag. Node ini berada di dua rantai sekaligus:
   rantai halaman (lewat nextInPage) dan rantai tag (lewat nextInTag) */
typedef struct MultilistRelation {
    ID pageId;
    ID tagId;
    struct MultilistRelation *nextInPage;
    struct MultilistRelation *nextInTag;
} MultilistRelation;

/* Header halaman: titik awal rantai halaman */
typedef struct MultilistPage {
    ID pageId;
    MultilistRelation *first;
    struct MultilistPage *next;
} MultilistPage;

/* Header tag: titik awal rantai tag */
typedef struct MultilistTag {
    ID tagId;
    MultilistRelation *first;
    struct MultilistTag *next;
} MultilistTag;

/* Invarian Multilist:
   - Header halaman berprefix 'P' dengan angka >= 1, unik, terurut menaik
     menurut angka. Header tag sama, berprefix 'T'.
   - Rantai halaman terurut menaik menurut angka ID tag.
     Rantai tag terurut menaik menurut angka ID halaman.
   - Setiap relasi ada tepat sekali di rantai halamannya dan tepat sekali di
     rantai tag-nya, dan kedua header-nya terdaftar.
   Kepemilikan memori: Multilist memiliki semua header dan relasi (dialokasi
   dengan malloc). Jangan menyalin struct Multilist yang sudah berisi node,
   dan panggil clearMultilist sebelum variabelnya keluar dari cakupan */
typedef struct Multilist {
    MultilistPage *firstPage;
    MultilistTag *firstTag;
} Multilist;

/* Prekondisi: m tidak NULL, dan m belum berisi node (belum pernah dibuat,
   atau sudah dikosongkan dengan clearMultilist) */
/* Membuat Multilist kosong: tidak ada header halaman maupun header tag */
void createMultilist(Multilist *m);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true jika tidak ada header halaman maupun header tag */
boolean isMultilistEmpty(const Multilist *m);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true dan mendaftarkan header halaman jika pageId berprefix
   'P', angkanya >= 1, belum terdaftar, dan alokasi berhasil. Header
   disisipkan terurut menurut angka.
   Mengembalikan false jika tidak, Multilist tidak diubah */
boolean addPageHeader(Multilist *m, ID pageId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true dan mendaftarkan header tag jika tagId berprefix 'T',
   angkanya >= 1, belum terdaftar, dan alokasi berhasil. Header disisipkan
   terurut menurut angka.
   Mengembalikan false jika tidak, Multilist tidak diubah */
boolean addTagHeader(Multilist *m, ID tagId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan pointer ke header pageId, atau NULL jika pageId bukan ID
   halaman yang valid atau belum terdaftar. Pointer valid sampai header
   dihapus (deletePageHeader atau clearMultilist) */
const MultilistPage *findPageHeader(const Multilist *m, ID pageId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan pointer ke header tagId, atau NULL jika tagId bukan ID tag
   yang valid atau belum terdaftar. Pointer valid sampai header dihapus
   (deleteTagHeader atau clearMultilist) */
const MultilistTag *findTagHeader(const Multilist *m, ID tagId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true jika pageId berprefix 'P', tagId berprefix 'T', dan
   pasangan keduanya ada. Mengembalikan false untuk lainnya, termasuk jika
   salah satu belum terdaftar */
boolean hasRelation(const Multilist *m, ID pageId, ID tagId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true dan memasang relasi jika pageId berprefix 'P' dan tagId
   berprefix 'T' (angka >= 1), keduanya sudah terdaftar, pasangannya belum
   ada, dan alokasi berhasil. Relasi disisipkan terurut di rantai halaman
   (menurut tag) dan di rantai tag (menurut halaman).
   Mengembalikan false jika tidak, Multilist tidak diubah */
boolean addRelation(Multilist *m, ID pageId, ID tagId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true dan melepas relasi jika pasangan pageId dan tagId ada:
   node diputus dari kedua rantai lalu dibebaskan, header tetap ada.
   Mengembalikan false jika tidak, Multilist tidak diubah */
boolean deleteRelation(Multilist *m, ID pageId, ID tagId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true jika header pageId ada: semua relasinya diputus dari
   rantai tag lalu dibebaskan, kemudian header-nya dibebaskan. Header tag
   tidak terhapus.
   Mengembalikan false jika pageId tidak valid atau belum terdaftar,
   Multilist tidak diubah */
boolean deletePageHeader(Multilist *m, ID pageId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan true jika header tagId ada: semua relasinya diputus dari
   rantai halaman lalu dibebaskan, kemudian header-nya dibebaskan. Header
   halaman tidak terhapus.
   Mengembalikan false jika tagId tidak valid atau belum terdaftar,
   Multilist tidak diubah */
boolean deleteTagHeader(Multilist *m, ID tagId);

/* Prekondisi: m tidak NULL */
/* Mengembalikan jumlah halaman yang memakai tag tagId (jumlah relasi di
   rantai tag). Mengembalikan 0 jika tagId tidak valid, belum terdaftar, atau
   tidak punya relasi */
int countTagPages(const Multilist *m, ID tagId);

/* Prekondisi: m tidak NULL */
/* Membebaskan semua relasi dan header. Setelah ini m kosong dan bisa dipakai
   lagi. Aman dipanggil berulang dan pada Multilist yang kosong */
void clearMultilist(Multilist *m);

/* Selektor penelusuran */
/* Prekondisi untuk semua selektor: argumen tidak NULL.
   Semua pointer yang dikembalikan hanya valid sampai node-nya dibebaskan
   (deleteRelation, deletePageHeader, deleteTagHeader, clearMultilist), jadi
   jangan dipakai lagi setelahnya. Saat menelusuri sambil menghapus, ambil
   node berikutnya dulu sebelum menghapus */
const MultilistPage *getFirstPageHeader(const Multilist *m);

const MultilistTag *getFirstTagHeader(const Multilist *m);

/* Mengembalikan NULL jika h adalah header terakhir */
const MultilistPage *getNextPageHeader(const MultilistPage *h);

const MultilistTag *getNextTagHeader(const MultilistTag *h);

ID getPageHeaderId(const MultilistPage *h);

ID getTagHeaderId(const MultilistTag *h);

/* Mengembalikan NULL jika header tidak punya relasi.
   Rantai halaman terurut menurut ID tag */
const MultilistRelation *getFirstRelationOfPage(const MultilistPage *h);

/* Mengembalikan NULL jika header tidak punya relasi.
   Rantai tag terurut menurut ID halaman */
const MultilistRelation *getFirstRelationOfTag(const MultilistTag *h);

/* Mengembalikan relasi berikutnya di rantai halaman yang sama, atau NULL */
const MultilistRelation *getNextRelationInPage(const MultilistRelation *r);

/* Mengembalikan relasi berikutnya di rantai tag yang sama, atau NULL */
const MultilistRelation *getNextRelationInTag(const MultilistRelation *r);

ID getRelationPageId(const MultilistRelation *r);

ID getRelationTagId(const MultilistRelation *r);

#endif