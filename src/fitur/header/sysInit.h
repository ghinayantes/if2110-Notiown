#ifndef SYSINIT_H
#define SYSINIT_H
#include "fitur/header/workspace.h"
#include "boolean.h"
#include <stdio.h>

#define MAX_CONFIG_PATH 512

typedef enum {
    LOAD_OK,
    LOAD_INVALID_ARGUMENT,
    LOAD_INCOMPLETE_CONFIG,
    LOAD_MEMORY_ERROR,
    LOAD_COUNTER_ERROR,
    LOAD_PAGES_ERROR,
    LOAD_TAGS_ERROR,
    LOAD_BLOCKS_ERROR,
    LOAD_LINKS_ERROR,
    LOAD_PAGE_TAGS_ERROR,
    LOAD_PAGE_RELATION_ERROR,
} LoadStatus;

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

/* Membaca pages.csv dan membangun Tree halaman.
   I.S. workspace telah diinisialisasi dan belum memiliki halaman.
        Counter telah dimuat dari workspace.csv.
   F.S. Jika berhasil, semua halaman masuk ke Workspace
        beserta relasi parent-child-nya.
        Jika gagal, hasil false dan Workspace mungkin
        berisi sebagian halaman; pemanggil wajib membuang
        Workspace sementara tersebut. */
boolean loadWorkspacePages(const char *path, Workspace *workspace);

/* Membaca blocks.csv ke Workspace.
   I.S. Workspace sudah memiliki seluruh Page.
   F.S. Jika berhasil, seluruh Block tersimpan sesuai
        halaman dan posisi masing-masing. */
boolean loadWorkspaceBlocks(const char *path, Workspace *workspace);

/* Membaca tags.csv ke Workspace.
   I.S. Workspace sudah diinisialisasi.
   F.S. Jika berhasil, seluruh Tag terdaftar. */
boolean loadWorkspaceTags(const char *path, Workspace *workspace);

/* Membaca links.csv ke Graph Workspace.
   I.S. Seluruh Page sudah dimuat.
   F.S. Jika berhasil, seluruh link terdaftar. */
boolean loadWorkspaceLinks(const char *path, Workspace *workspace);

/* Membaca page_tags.csv ke Multilist Workspace.
   I.S. Seluruh Page dan Tag sudah dimuat.
   F.S. Jika berhasil, seluruh relasi terdaftar. */
boolean loadWorkspacePageTags(const char *path, Workspace *workspace);

/* Memuat seluruh konfigurasi jurnal dari folder.
   I.S. workspace sudah berhasil diinisialisasi.
        path merupakan path folder konfigurasi.
   F.S. Jika berhasil, seluruh data lama diganti
        dengan data dari enam file CSV.
        Jika gagal, Workspace lama tidak berubah.
   Mengembalikan true jika berhasil, false jika gagal. */
boolean loadWorkspaceFromFolder(
    const char *path,
    Workspace *workspace
);

/* Menjalankan proses inisialisasi NangorNotes.
   I.S. workspace sudah berhasil diinisialisasi.
   F.S. Jika konfigurasi berhasil dimuat, Workspace
        berisi data jurnal dan fungsi mengembalikan true.
        Jika input berakhir sebelum berhasil, fungsi
        mengembalikan false dan Workspace lama tetap utuh. */
boolean initializeNotes(Workspace *workspace);

/* Memuat konfigurasi dengan informasi tahap kegagalan.
   Jika gagal, Workspace lama tidak berubah.
   status berisi LOAD_OK jika berhasil, atau kode kesalahan. */
boolean loadWorkspaceFromFolderDetailed(
    const char *path,
    Workspace *workspace,
    LoadStatus *status
);

boolean loadWorkspacePagesDetailed(
    const char *path,
    Workspace *workspace,
    LoadStatus *status
);

boolean loadWorkspaceCounterStream(FILE *file, Workspace *workspace);

boolean loadWorkspacePagesStream(
    FILE *file,
    Workspace *workspace,
    LoadStatus *status
);

boolean loadWorkspaceTagsStream(FILE *file, Workspace *workspace);
boolean loadWorkspaceLinksStream(FILE *file, Workspace *workspace);
boolean loadWorkspacePageTagsStream(FILE *file, Workspace *workspace);
boolean loadWorkspaceBlocksStream(FILE *file, Workspace *workspace);

#endif
