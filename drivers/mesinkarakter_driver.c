#include <stdio.h>
#include "adt/header/mesin/mesinkarakter.h"

int main(void) {
    printf("Masukkan karakter (akhiri dengan ;): ");
    START();
    while (!EOP) {
        putchar(currentChar);
        ADV();
    }
    printf("\nEOP=%d\n", EOP);
    return 0;
}
