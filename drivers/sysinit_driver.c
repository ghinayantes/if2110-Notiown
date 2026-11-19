#include <stdio.h>
#include "fitur/header/sysInit.h"

int main(void) {
    const char *folders[] = {
        "sample-data/jurnal",
        "sample-data/kosong",
        "sample-data/tidak-ada"
    };

    int i;

    for (i = 0; i < 3; i++) {
        printf("Folder: %s\n", folders[i]);
        printf("Ditemukan: %d\n", isFolderFound(folders[i]));
        printf("Konfigurasi lengkap: %d\n\n",
               isConfigComplete(folders[i]));
    }

    return 0;
}
