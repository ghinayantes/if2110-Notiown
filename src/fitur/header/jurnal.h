#ifndef JURNAL_H
#define JURNAL_H

#include "boolean.h"
#include "adt/header/graph/graph.h"
#include "adt/header/sederhana/idcounter.h"
#include "adt/header/tree/tree.h"

/* Seluruh data jurnal yang sedang dipakai.
   Kepemilikan memori: jurnal memiliki semua node tree, Page yang ditunjuk
   node, graph link, dan data tag. Jangan menyalin struct yang sudah berisi data, 
   dan panggil clearJurnal sebelum keluar.
   dirty bernilai true jika ada perubahan sejak jurnal dibuat atau disimpan */
typedef struct {
    Tree pages;
    Graph links;
    IDCounter counter;
    boolean dirty;
} Jurnal;

/* Prekondisi: j tidak NULL dan belum berisi data */
/* Membuat jurnal kosong: hanya [P0] Workspace, counter = 1, dirty = false.
   Mengembalikan false jika alokasi gagal */
boolean createJurnal(Jurnal *j);

/* Membebaskan seluruh data jurnal. Setelah ini j harus dibuat ulang dengan
   createJurnal sebelum dipakai */
void clearJurnal(Jurnal *j);

/* NEW: mengosongkan jurnal lalu membuat jurnal kosong baru.
   File yang pernah disimpan tidak disentuh */
boolean resetJurnal(Jurnal *j);

#endif
