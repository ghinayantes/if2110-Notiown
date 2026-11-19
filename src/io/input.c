#include "io/header/input.h"
#include "adt/header/mesin/mesinkata.h"

#include <stdio.h>

InputStatus readWord(char *buf) {
    InputStatus status = INPUT_OK;
    STARTKATA();
    if (EndWord) return (currentChar == EOF) ? INPUT_EOF : INPUT_INVALID;
    if (WordOverflow) status = INPUT_INVALID;
    else strcopy(buf, currentKata.contents);
    ADVKATA();
    if (!EndWord) status = INPUT_INVALID;
    while (!EndWord) ADVKATA();
    return status;
}

boolean promptWord(const char *prompt, char *buf) {
    printf("%s\n>>> ", prompt);
    return readWord(buf) == INPUT_OK;
}

boolean promptConfirm(const char *question) {
    char answer[MAX_LEN + 1];
    if (promptWord(question, answer)) {
        if (strcompcase(answer, "Y") == 0) return true;
        if (strcompcase(answer, "N") == 0) return false;
    }
    printf("Jawaban harus Y atau N.\n");
    return false;
}
