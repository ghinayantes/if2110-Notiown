#ifndef ENCRYPTEDSTORAGE_H
#define ENCRYPTEDSTORAGE_H

#include <stddef.h>

#include "boolean.h"
#include "fitur/header/workspace.h"

/* Menghasilkan CSV di RAM menggunakan writer F09.
   index: 0=workspace, 1=pages, 2=blocks,
          3=tags, 4=links, 5=page_tags.

   Jika berhasil, *buffer harus dibebaskan oleh pemanggil
   menggunakan free().
*/
boolean serializeCSVToMemory(
    const Workspace *workspace,
    int index,
    char **buffer,
    size_t *length
);

#include <stdint.h>

/* Menyimpan enam CSV terenkripsi menggunakan kunci XTEA.
   key berisi empat bilangan 32-bit.
   Tidak mengubah Workspace. */
boolean saveEncryptedWorkspace(
    const char *folder,
    const Workspace *workspace,
    const uint32_t key[4]
);

/* Membaca dan mendekripsi satu file .csv.enc ke RAM.
   index mengikuti urutan enam file pada SAVE.
   Pemanggil wajib free(*buffer) setelah selesai. */
boolean decryptCSVToMemory(
    const char *folder,
    int index,
    const uint32_t key[4],
    char **buffer,
    size_t *length
);

/* Memuat enam file terenkripsi.
   Workspace aktif hanya diganti jika seluruh LOAD berhasil. */
boolean loadEncryptedWorkspace(
    const char *folder,
    Workspace *workspace,
    const uint32_t key[4]
);

typedef enum {
    B06_OK,
    B06_INVALID_ARGUMENT,
    B06_FOLDER_ERROR,
    B06_MEMORY_ERROR,
    B06_SERIALIZE_ERROR,
    B06_RANDOM_ERROR,
    B06_ENCRYPT_ERROR,
    B06_FILE_WRITE_ERROR,
    B06_FILE_MISSING,
    B06_FILE_READ_ERROR,
    B06_FILE_FORMAT_ERROR,
    B06_KEY_OR_CORRUPT,
    B06_CSV_ERROR
} B06Error;

B06Error getB06Error(void);

#endif
