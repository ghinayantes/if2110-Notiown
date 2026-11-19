#ifndef INPUT_H
#define INPUT_H

#include "boolean.h"
#include "adt/header/sederhana/string.h"

/* Seluruh pembacaan memakai Mesin Kata, satu masukan diakhiri ';'.
   Setiap fungsi selalu menghabiskan masukan sampai ';'*/

typedef enum {
    INPUT_OK,
    INPUT_INVALID,
    INPUT_EOF
} InputStatus;

/* Prekondisi: buff berukuran minimal MAX_LEN + 1 */
/* Membaca masukan yang berisi tepat satu kata ke buff.
   INPUT_INVALID jika masukan kosong, lebih dari satu kata, atau terlalu
   panjang. INPUT_EOF jika stdin sudah habis */
InputStatus readWord(char *buf);

/* Mencetak prompt lalu baris ">>> ", kemudian memanggil readWord.
   Mengembalikan true hanya jika hasilnya INPUT_OK */
boolean promptWord(const char *prompt, char *buf);

boolean promptText(const char *prompt, char *buf);

/* Mencetak pertanyaan, lalu membaca jawaban Y atau N (huruf besar/kecil).
   Mengembalikan true untuk Y dan false untuk N; untuk jawaban
   lain mencetak pesan kesalahan lalu mengembalikan false */
boolean promptConfirm(const char *question);

#endif
