#ifndef STRING_H
#define STRING_H

#include "boolean.h"

/* Panjang teks maksimal, tidak termasuk '\0'.
   Setiap buffer string dideklarasikan berukuran MAX_LEN + 1. */
#define MAX_LEN 1024
#define MAX_INT 2147483647  // 32 bit

/* Menyalin str2 ke str1.
   I.S. str1 dan str2 tidak NULL; str1 berukuran minimal MAX_LEN + 1;
        str2 diakhiri '\0'.
   F.S. Jika panjang str2 <= MAX_LEN, str1 berisi salinan str2 dan str1 dikembalikan.
        Jika panjang str2 > MAX_LEN, mengembalikan NULL dan str1 tidak berubah. */
char *strcopy(char *str1, const char *str2);

/* Mengubah satu karakter ke huruf kecil */
/* Mengembalikan 'a'..'z' untuk 'A'..'Z'. Karakter lain dikembalikan apa adanya
   (angka, tanda baca, spasi, dan karakter non-ASCII) */
char tolowerchar(char c);

/* Prekondisi: str1 dan str2 tidak NULL, keduanya berakhir dengan '\0' */
/* Membandingkan dua string secara leksikografis tanpa membedakan huruf
   besar/kecil, dengan aturan yang sama seperti strcomp (karakter dibandingkan
   sebagai unsigned char, string yang lebih pendek duluan jika awalannya sama).
   Mengembalikan negatif jika str1 < str2, 0 jika sama, positif jika str1 > str2.
   Hasil 0 tidak berarti string identik: "Portal" dan "portal" menghasilkan 0 */
int strcompcase(const char *str1, const char *str2);

/* I.S. str1 dan str2 tidak NULL dan diakhiri '\0'.
   Mengembalikan < 0 jika str1 < str2, 0 jika sama, > 0 jika str1 > str2
   (perbandingan leksikografis, karakter dianggap unsigned char). */
int strcomp(const char *str1, const char *str2);

/* Menghitung panjang string, tidak termasuk '\0' */
/* Prekondisi: str tidak NULL, berakhir dengan '\0' */
/* Mengembalikan jumlah karakter sebelum '\0' */
int strlength(const char *str);

/* I.S. str1 dan str2 tidak NULL dan diakhiri '\0'.
   Mengembalikan true jika str1 dan str2 sama persis. */
boolean strequal(const char *str1, const char *str2);

/* I.S. str tidak NULL dan diakhiri '\0'.
   Mengembalikan true jika str tidak berisi karakter apa pun. */
boolean isstrempty(const char *str);

/* Mengubah str menjadi bilangan bulat tak negatif.
   I.S. str dan hasil tidak NULL; str diakhiri '\0'.
   F.S. Jika str tidak kosong, hanya berisi digit '0'-'9', dan nilainya <= MAX_INT,
        *hasil berisi nilainya dan mengembalikan true.
        Jika tidak, mengembalikan false dan *hasil tidak berubah. */
boolean strtoint(const char *str, int *hasil);

/* Prekondisi: haystack dan needle tidak NULL, keduanya berakhir dengan '\0' */
/* Mengembalikan true jika needle muncul di posisi mana pun dalam haystack
   (awal, tengah, atau akhir), tanpa membedakan huruf besar/kecil.
   Jika needle kosong, mengembalikan true (seperti strstr).
   Validasi kata kunci kosong adalah tugas lapisan input, bukan fungsi ini */
boolean strcontainscase(const char *haystack, const char *needle);

/* Mengecek apakah str kosong atau hanya berisi karakter blank */
/* Karakter blank: spasi (' ') dan tab ('\t'). Newline tidak dihitung,
   buang '\n' sisa fgets di lapisan input sebelum memanggil fungsi ini */
/* Prekondisi: str tidak NULL, berakhir dengan '\0' */
/* Mengembalikan true jika str "" atau semua karakternya blank.
   Berbeda dengan isstrempty: isstrempty("   ") false, isstrblank("   ") true.
   String kosong "" true untuk keduanya */
boolean isstrblank(const char *str);

/* Prekondisi: str tidak NULL, berakhir dengan '\0' */
/* Mengembalikan true jika str berisi minimal satu '\n'.
   Hanya '\n' yang dihitung, '\r' dan karakter lain tidak */
boolean strhasnewline(const char *str);

#endif