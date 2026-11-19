#include "adt/header/mesin/mesinkata.h"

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

static void csvAppend(CSVField *field, int c, boolean *overflow) {
    if (field->length < MAX_CSV_FIELD - 1) {
        field->contents[field->length++] = (char)c;
    } else {
        *overflow = true;
    }
}

static CSVStatus csvFinish(CSVField *field, boolean overflow) {
    field->contents[field->length] = '\0';

    if (currentChar == ',') {
        ADV();
        return overflow ? CSV_OVERFLOW : CSV_COMMA;
    }

    if (currentChar == '\r') {
        ADV();
        if (currentChar == '\n') ADV();
        return overflow ? CSV_OVERFLOW : CSV_EOL;
    }

    if (currentChar == '\n') {
        ADV();
        return overflow ? CSV_OVERFLOW : CSV_EOL;
    }

    return overflow ? CSV_OVERFLOW : CSV_EOF;
}

static void csvSkipRecord(void) {
    while (!EOP && currentChar != '\r' && currentChar != '\n') {
        ADV();
    }

    if (currentChar == '\r') ADV();
    if (currentChar == '\n') ADV();
}

CSVStatus READCSVFIELD(CSVField *field) {
    boolean overflow = false;
    boolean quoted;

    if (field == NULL) return CSV_INVALID;

    field->length = 0;
    field->contents[0] = '\0';
    field->quoted = false;

    if (EOP) return CSV_EOF;

    quoted = (currentChar == '"');
    field->quoted = quoted;

    if (quoted) {
        ADV();

        while (!EOP) {
            if (currentChar == '"') {
                ADV();

                if (currentChar == '"') {
                    csvAppend(field, '"', &overflow);
                    ADV();
                } else {
                    if (EOP || currentChar == ',' ||
                        currentChar == '\r' || currentChar == '\n') {
                        return csvFinish(field, overflow);
                    }

                    csvSkipRecord();
                    return CSV_INVALID;
                }
            } else {
                if (currentChar == '\r' || currentChar == '\n') {
                    csvSkipRecord();
                    return CSV_INVALID;
                }

                csvAppend(field, currentChar, &overflow);
                ADV();
            }
        }

        return CSV_INVALID;
    }

    while (!EOP && currentChar != ',' &&
           currentChar != '\r' && currentChar != '\n') {
        if (currentChar == '"') {
            csvSkipRecord();
            return CSV_INVALID;
        }

        csvAppend(field, currentChar, &overflow);
        ADV();
    }

    return csvFinish(field, overflow);
}
