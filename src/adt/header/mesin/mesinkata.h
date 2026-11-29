#ifndef MESINKATA_H
#define MESINKATA_H

#include "mesinkarakter.h"
#include "adt/header/sederhana/string.h"

#define MAX_KATA (MAX_LEN + 1)

typedef struct {
    char contents[MAX_KATA];
    int length;
} Kata;

extern Kata currentKata;
extern boolean EndWord;
extern boolean WordOverflow;

/* Melewati spasi, tab, dan newline dari sumber aktif.
   I.S. Mesin karakter sudah aktif.
   F.S. currentChar berada pada karakter bukan blank atau EOP. */
void IgnoreBlanks(void);

/* Mengambil kata pertama dari stdin.
   I.S. Mesin dalam keadaan sembarang.
   F.S. currentKata berisi kata pertama jika ada, EndWord sesuai akhir input. */
void STARTKATA(void);

/* Mengambil kata pertama dari file.
   I.S. file valid dan terbuka untuk dibaca.
   F.S. currentKata berisi kata pertama jika ada, EndWord sesuai EOF. */
void STARTKATAFILE(FILE *file);

/* Mengambil kata berikutnya.
   I.S. STARTKATA/STARTKATAFILE sudah dipanggil.
   F.S. currentKata berisi kata berikutnya atau kosong jika akhir input. */
void ADVKATA(void);

/* Menyalin kata dari posisi currentChar saat ini.
   I.S. currentChar bukan blank dan belum EOP.
   F.S. currentKata terisi sampai blank/EOP; WordOverflow true jika terlalu panjang. */
void CopyKata(void);

#endif
