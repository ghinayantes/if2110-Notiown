#include "adt/header/mesin/mesinkarakter.h"

int currentChar = EOF;
boolean EOP = true;
static FILE *activeSource = NULL;
static boolean terminalMode = true;

static void updateEOP(void) {
    EOP = (currentChar == EOF || (terminalMode && currentChar == MARK));
}

void START(void) {
    activeSource = stdin;
    terminalMode = true;
    do {
        currentChar = fgetc(activeSource);
    } while (currentChar == '\n' || currentChar == '\r');
    updateEOP();
}

void STARTFILE(FILE *file) {
    activeSource = file;
    terminalMode = false;
    currentChar = (activeSource == NULL) ? EOF : fgetc(activeSource);
    updateEOP();
}

void ADV(void) {
    if (EOP || activeSource == NULL) return;
    currentChar = fgetc(activeSource);
    updateEOP();
}

boolean FINISHLINE(void) {
    int c;
    boolean valid = true;

    if (currentChar != MARK) {
        return false;
    }

    c = getchar();

    while (c != '\n' && c != EOF) {
        if (c != '\r') {
            valid = false;
        }
        c = getchar();
    }

    return valid;
}
