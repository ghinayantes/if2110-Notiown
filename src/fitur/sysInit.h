#ifndef SYSINIT_H
#define SYSINIT_H
#include "fitur/workspace.h"
#include "boolean.h"

#define MAX_CONFIG_PATH 512

/* Memeriksa keberadaan folder konfigurasi.
   I.S. path adalah string valid.
   F.S. Mengembalikan true jika path merupakan direktori. */
boolean isFolderFound(const char *path);

/* Memeriksa enam file konfigurasi NangorNotes.
   I.S. path menunjuk folder konfigurasi.
   F.S. Mengembalikan true jika seluruh file dapat dibuka
        untuk dibaca, false jika ada yang gagal. */
boolean isConfigComplete(const char *path);

/* Membaca path konfigurasi dari stdin menggunakan Mesin Karakter.
   I.S. path menunjuk buffer berukuran MAX_CONFIG_PATH.
   F.S. Jika input valid dan diakhiri MARK, path berisi
        string tanpa MARK dan fungsi mengembalikan true.
        Jika input kosong, terlalu panjang, atau EOF
        sebelum MARK, mengembalikan false. */
boolean readConfigPath(char *path);

/* Membaca counter ID dari workspace.csv.
   I.S. path adalah folder konfigurasi yang tersedia.
        workspace sudah berhasil diinisialisasi.
   F.S. Jika file valid, counter Workspace diperbarui.
        Jika gagal, counter lama tidak berubah.
   Mengembalikan true jika berhasil, false jika gagal. */
boolean loadWorkspaceCounter(const char *path, Workspace *workspace);

#endif
