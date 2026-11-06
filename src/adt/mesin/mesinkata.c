#include "mesinkata.h"

Kata currentKata = {{0}, 0};
boolean EndWord = true;
boolean WordOverflow = false;

static boolean isBlank(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static void clearKata(void) {
    currentKata.length = 0;
    currentKata.contents[0] = '\0';
    WordOverflow = false;
}

void IgnoreBlanks(void) {
    while (!EOP && isBlank(currentChar)) ADV();
}

void CopyKata(void) {
    clearKata();
    while (!EOP && !isBlank(currentChar)) {
        if (currentKata.length < MAX_KATA - 1) {
            currentKata.contents[currentKata.length++] = (char)currentChar;
        } else {
            WordOverflow = true;
        }
        ADV();
    }
    currentKata.contents[currentKata.length] = '\0';
}

void ADVKATA(void) {
    IgnoreBlanks();
    EndWord = EOP;
    if (EndWord) {
        clearKata();
    } else {
        CopyKata();
    }
}

void STARTKATA(void) {
    START();
    ADVKATA();
}

void STARTKATAFILE(FILE *file) {
    STARTFILE(file);
    ADVKATA();
}
