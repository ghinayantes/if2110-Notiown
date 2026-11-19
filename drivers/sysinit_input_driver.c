#include <stdio.h>
#include "fitur/header/sysInit.h"

int main(void) {
    char path[MAX_CONFIG_PATH];
    boolean valid = false;

    puts("Selamat datang di NangorNotes!");

    while (!valid) {
        printf("Masukkan folder konfigurasi:\n>>> ");
        fflush(stdout);

        if (!readConfigPath(path)) {
            if (feof(stdin)) {
                puts("\nInput berakhir.");
                return 1;
            }

            puts("Input path tidak valid.");
            continue;
        }

        if (!isFolderFound(path)) {
            puts("Pemuatan gagal: folder tidak ditemukan.");
            continue;
        }

        if (!isConfigComplete(path)) {
            puts("Pemuatan gagal: file konfigurasi tidak lengkap.");
            continue;
        }

        valid = true;
    }

    puts("Folder konfigurasi ditemukan dan lengkap.");
    return 0;
}
