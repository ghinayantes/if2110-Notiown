#ifndef MESINKARAKTER_H
#define MESINKARAKTER_H

#include <stdio.h>
#include "boolean.h"

#define MARK ';'
#define MAX_CSV_FIELD 4096

extern int currentChar;
extern boolean EOP;

typedef struct {
    char contents[MAX_CSV_FIELD];
    int length;
    boolean quoted;
} CSVField;

typedef enum {
    CSV_COMMA,
    CSV_EOL,
    CSV_EOF,
    CSV_INVALID,
    CSV_OVERFLOW
} CSVStatus;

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

/* Membaca satu field CSV dari sumber file aktif.
   I.S. STARTFILE telah dipanggil.
   F.S. field berisi teks hasil pembacaan.
        Status menunjukkan akhir field atau kesalahan.
        Jika berhasil, posisi pembacaan berpindah
        ke awal field atau record berikutnya. */
CSVStatus READCSVFIELD(CSVField *field);

/* Menghabiskan sisa baris setelah MARK pada input terminal.
   I.S. START telah dipanggil dan currentChar == MARK.
   F.S. Seluruh karakter sampai newline atau EOF dikonsumsi.
        Mengembalikan true jika tidak ada karakter tambahan
        selain '\r' sebelum akhir baris.
        Mengembalikan false jika ditemukan karakter tambahan. */
boolean FINISHLINE(void);

#endif
