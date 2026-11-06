#include <stdio.h>
#include "adt/header/mesin/mesinkata.h"

int main(void) {
    printf("Masukkan kata-kata (akhiri dengan ;): ");
    STARTKATA();
    while (!EndWord) {
        printf("Kata: %s (panjang: %d, overflow: %d)\n",
               currentKata.contents, currentKata.length, WordOverflow);
        ADVKATA();
    }
    return 0;
}
