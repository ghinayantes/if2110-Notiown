#ifndef ID_H
#define ID_H

#include "boolean.h"

typedef struct {
    char prefix;   /* 'P' (halaman), 'B' (blok), atau 'T' (tag) */
    int angka;     /* >= 0 */
} ID;

/* konstruktor */
ID createID(char prefix, int angka);

/* Parsing string menjadi ID, misalnya "P3" menjadi ID('P', 3) */
/* Prekondisi: s dan hasil tidak NULL, s berakhir dengan '\0' */
/* Mengembalikan true dan mengisi *hasil jika s valid:
   karakter pertama 'P'/'B'/'T' (huruf besar), sisanya hanya digit,
   tidak ada nol di depan (kecuali angkanya memang 0), dan tidak overflow.
   Mengembalikan false jika tidak valid, *hasil tidak diubah */
boolean parseID(const char *s, ID *hasil);

/* Parsing dengan prefix yang diharapkan */
/* Prekondisi: sama dengan parseID */
/* Mengembalikan true jika s valid dan prefix-nya sama dengan prefixHarap */
boolean parseIDPrefix(const char *s, char prefixHarap, ID *hasil);

/* Mengecek apakah id adalah P0 */
boolean isP0(ID id);

/* Membandingkan dua ID: prefix dulu, baru angka */
/* Mengembalikan negatif jika a < b, 0 jika sama, positif jika a > b */
int compareID(ID a, ID b);

/* Mengecek apakah dua ID sama */
boolean isEqualID(ID a, ID b);

/* untuk mencetak ID */
void printID(ID id);

/* Menulis id ke buffer sebagai string */
/* Prekondisi: buf tidak NULL, bufSize = ukuran buffer termasuk '\0' */
/* Mengembalikan true jika muat dan buf terisi,
   false jika bufSize kurang, buf tidak diubah */
boolean IDtoString(ID id, char *buf, int bufSize);

#endif