#ifndef SAVE_H
#define SAVE_H

#include <stdio.h>

#include "boolean.h"
#include "fitur/header/workspace.h"

/* Menulis counter Workspace ke format workspace.csv.
   Tidak mengubah Workspace dan tidak menutup file.
   Mengembalikan false jika penulisan gagal. */
boolean writeWorkspaceCSV(FILE *file, const Workspace *workspace);

/* Menulis seluruh halaman, kecuali P0, ke pages.csv.
   Tidak mengubah Workspace dan tidak menutup file.
   Mengembalikan false jika penulisan gagal. */
boolean writePagesCSV(FILE *file, const Workspace *workspace);

/* Menulis seluruh blok sesuai urutan pada setiap halaman.
   Position dimulai dari 1 untuk setiap halaman.
   Tidak mengubah Workspace dan tidak menutup file. */
boolean writeBlocksCSV(FILE *file, const Workspace *workspace);

/* Menulis seluruh katalog Tag ke tags.csv.
   Tidak mengubah Workspace dan tidak menutup file.
   Mengembalikan false jika penulisan gagal. */
boolean writeTagsCSV(FILE *file, const Workspace *workspace);

/* Menulis seluruh hubungan berarah antarhalaman ke links.csv.
   Tidak mengubah Workspace dan tidak menutup file.
   Mengembalikan false jika penulisan gagal. */
boolean writeLinksCSV(FILE *file, const Workspace *workspace);

/* Menulis seluruh relasi halaman dan Tag ke page_tags.csv.
   Tidak mengubah Workspace dan tidak menutup file.
   Mengembalikan false jika penulisan gagal. */
boolean writePageTagsCSV(FILE *file, const Workspace *workspace);

/* Menyimpan Workspace ke enam CSV dalam folder tujuan.
   Jika folder belum tersedia, folder dibuat.
   Jika folder sudah ada, enam CSV diperbarui.
   Parent directory harus sudah tersedia.
   Mengembalikan false jika penyimpanan gagal.
   Dirty menjadi false hanya jika seluruh penulisan berhasil. */
boolean saveWorkspaceToFolder(const char *path, Workspace *workspace);

#endif
