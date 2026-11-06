#ifndef MESINKARAKTER_H
#define MESINKARAKTER_H

#include <stdio.h>
#include "boolean.h"

#define MARK ';'

extern int currentChar;
extern boolean EOP;

/* Memulai pembacaan dari stdin.
   I.S. Mesin dalam keadaan sembarang.
   F.S. Sumber menjadi stdin, karakter pertama dibaca.
        EOP true jika MARK atau EOF ditemukan. */
void START(void);

/* Memulai pembacaan dari file yang sudah terbuka.
   I.S. file != NULL dan terbuka untuk dibaca.
   F.S. Sumber menjadi file, karakter pertama dibaca.
        EOP true hanya jika EOF ditemukan. */
void STARTFILE(FILE *file);

/* Memajukan karakter dari sumber aktif.
   I.S. START atau STARTFILE telah dipanggil.
   F.S. Jika belum EOP, karakter berikutnya dibaca.
        Di stdin, MARK/EOF mengakhiri pembacaan;
        di file, hanya EOF mengakhiri pembacaan. */
void ADV(void);

#endif
