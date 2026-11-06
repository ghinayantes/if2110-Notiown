#ifndef PAGESTATS_H
#define PAGESTATS_H

#include "boolean.h"

/* Statistik satu halaman beserta seluruh subhalamannya (F03 PAGESTATS).
   Invarian: 0 <= checklistsDone <= checklists <= blocks.
   Checklist termasuk blok, jadi jumlahnya tidak mungkin lebih banyak dari blok.
   Statistik tidak dibuat langsung dari Page, karena blok halaman ada di ADT Block.
   Rekursi atas subhalaman dikerjakan di modul fitur PAGESTATS. */
typedef struct {
    int pages;            /* P0 tidak dihitung sebagai halaman */
    int blocks;          
    int checklists;       
    int checklistsDone;   
    int depth;            /* banyak hubungan parent-child terpanjang di bawah halaman, hubungan P0 ke anaknya tetap dihitung */
} PageStats;

/* Statistik kosong: semua 0 */
/* Prekondisi: s tidak NULL */
/* Identitas untuk mergeStats: mergeStats(X, kosong) = X.
   Dipakai untuk P0 dan sebagai nilai awal */
void createEmptyStats(PageStats *s);

/* Statistik satu halaman tanpa blok dan tanpa subhalaman */
/* Prekondisi: s tidak NULL */
/* F.S. pages = 1, kedalaman 0, sisanya 0 (halaman itu sendiri ikut dihitung) */
void createPageStats(PageStats *s);

/* Menambahkan satu blok ke statistik */
/* Prekondisi: s tidak NULL */
/* Blok selalu +1, checklist +1 jika isCheck, selesai +1 jika isDone.
   Mengembalikan true jika berhasil.
   Mengembalikan false jika isDone true tapi isCheck false (TEXT + DONE
   tidak masuk akal), s tidak diubah. Ini menjaga invarian */
boolean addBlockToStats(PageStats *s, boolean isCheck, boolean isDone);

/* Menggabungkan dua statistik */
/* Empat hitungan dijumlah, kedalaman diambil yang terbesar (max, bukan jumlah).
   Komutatif: mergeStats(a, b) = mergeStats(b, a) */
PageStats mergeStats(PageStats a, PageStats b);

/* Menaikkan level statistik: salinan s dengan kedalaman + 1, hitungan lain tetap */
/* Dipakai saat hasil subhalaman dibawa ke parent-nya, sebelum mergeStats */
PageStats liftStats(PageStats s);

/* Selektor */
int getStatsPages(const PageStats *s);

int getStatsBlocks(const PageStats *s);

int getStatsChecklists(const PageStats *s);

int getStatsChecklistsDone(const PageStats *s);

int getStatsDepth(const PageStats *s);

#endif