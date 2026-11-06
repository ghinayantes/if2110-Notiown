#include <stdio.h>
#include "adt/header/mesin/mesinkata.h"

int main(int argc, char **argv) {
    FILE *file;
    CSVField field;
    CSVStatus status;

    if (argc != 2) {
        fprintf(stderr, "Pemakaian: %s file.csv\n", argv[0]);
        return 2;
    }

    file = fopen(argv[1], "r");

    if (!file) {
        perror("Gagal membuka CSV");
        return 2;
    }

    STARTFILE(file);

    while (!EOP) {
        status = READCSVFIELD(&field);
        printf("[%d] %s\n", (int)status, field.contents);

        if (status == CSV_INVALID || status == CSV_OVERFLOW) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}
