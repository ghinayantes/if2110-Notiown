#ifndef SAVECOMMAND_H
#define SAVECOMMAND_H

#include "boolean.h"
#include "fitur/header/workspace.h"

/* Menjalankan perintah SAVE secara interaktif.
   Mengembalikan false agar dispatcher tidak menandai dirty.
   Jika berhasil, Workspace ditandai sudah tersimpan. */
boolean commandSave(Workspace *workspace);

/* Menjalankan perintah LOAD secara interaktif.
   Meminta konfirmasi jika ada perubahan belum disimpan.
   Mengembalikan false agar dispatcher tidak menandai dirty.
   Jika gagal, Workspace lama dipertahankan. */
boolean commandLoad(Workspace *workspace);

#endif
