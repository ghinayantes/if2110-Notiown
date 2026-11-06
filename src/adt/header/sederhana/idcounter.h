#ifndef IDCOUNTER_H
#define IDCOUNTER_H

#include "boolean.h"
#include "adt/header/sederhana/id.h"

/* Versi skema yang didukung (kolom schema_version di workspace.csv) */
#define SCHEMA_VERSION 1

/* Counter auto-increment untuk ID halaman (P), blok (B), dan tag (T).
   Setiap counter menyimpan angka ID berikutnya yang akan dipakai (>= 1).
   Counter tidak pernah turun: ID yang sudah dipakai tidak dipakai kembali,
   termasuk setelah penghapusan atau undo.
   Nama sengaja bukan Workspace, karena [P0] Workspace sudah dipakai di spek. */
typedef struct {
    int schemaVersion;   /* selalu SCHEMA_VERSION */
    int nextPage;        /* >= 1 */
    int nextBlock;       /* >= 1 */
    int nextTag;         /* >= 1 */
} IDCounter;

/* Reset ke kondisi kosong (NEW): schema = 1, ketiga counter = 1 */
/* Prekondisi: c tidak NULL */
void resetCounter(IDCounter *c);

/* Membuat counter dari 4 angka hasil parsing CSV (LOAD) */
/* Prekondisi: hasil tidak NULL */
/* Mengembalikan true dan mengisi *hasil jika schema == SCHEMA_VERSION
   dan ketiga counter >= 1.
   Mengembalikan false jika tidak, *hasil tidak diubah.
   Parsing CSV bukan tugas ADT ini */
boolean createCounter(int schema, int nextPage, int nextBlock, int nextTag, IDCounter *hasil);

/* Melihat ID berikutnya untuk prefix 'P'/'B'/'T' tanpa mengubah counter */
/* Prekondisi: c dan hasil tidak NULL */
/* Mengembalikan true dan mengisi *hasil jika prefix dikenal.
   Mengembalikan false jika prefix tidak dikenal, *hasil tidak diubah */
boolean peekID(const IDCounter *c, char prefix, ID *hasil);

/* Mengambil ID berikutnya untuk prefix, lalu counter prefix itu naik satu */
/* Prekondisi: c dan hasil tidak NULL */
/* Mengembalikan true, mengisi *hasil, dan menaikkan counter jika berhasil.
   Mengembalikan false jika prefix tidak dikenal atau counter sudah MAX_INT,
   *hasil dan counter tidak diubah.
   Urutan pemakaian: validasi input dulu, baru takeID. Jika pembuatan data
   masih mungkin gagal, pakai peekID dulu dan takeID setelah berhasil,
   supaya ID tidak terbuang */
boolean takeID(IDCounter *c, char prefix, ID *hasil);

/* Mengecek apakah id sudah "terpakai" menurut counter (LOAD) */
/* Prekondisi: c tidak NULL */
/* Mengembalikan true jika prefix dikenal dan 1 <= id.angka < counter prefix-nya.
   Syaratnya "lebih kecil dari counter", bukan "sama dengan max + 1",
   jadi celah ID (counter 10, ID tertinggi P3) tetap valid.
   P0 sebagai parent_id dicek terpisah oleh modul LOAD.
   Memeriksa seluruh ID yang dibaca adalah tugas modul LOAD */
boolean isIDBelowCounter(const IDCounter *c, ID id);

/* Selektor (SAVE) */
int getSchemaVersion(const IDCounter *c);

int getNextPage(const IDCounter *c);

int getNextBlock(const IDCounter *c);

int getNextTag(const IDCounter *c);

#endif