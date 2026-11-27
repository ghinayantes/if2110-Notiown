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
    if (currentChar != MARK) status = INPUT_INVALID;
    return status;
}

boolean promptWord(const char *prompt, char *buf) {
    printf("%s\n>>> ", prompt);
    return readWord(buf) == INPUT_OK;
}

static boolean isBlankChar(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

boolean promptText(const char *prompt, char *buf) {
    int len = 0;
    boolean overflow = false;
    printf("%s\n>>> ", prompt);
    START();
    IgnoreBlanks();
    while (!EOP) {
        if (len < MAX_LEN) buf[len++] = (char)currentChar;
        else if (!isBlankChar(currentChar)) overflow = true;
        ADV();
    }
    while (len > 0 && isBlankChar(buf[len - 1])) len--;
    buf[len] = '\0';
    return len > 0 && !overflow && currentChar == MARK;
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
