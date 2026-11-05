#include "adt/header/sederhana/id.h"
#include "adt/header/sederhana/string.h"

#include <stdio.h>

ID createID(char prefix, int angka) {
    ID id;
    id.prefix = prefix;
    id.angka = angka;
    return id;
}

boolean parseID(const char *s, ID *hasil) {
    int angka;
    if (*s == '\0') {
        return false;
    }
    if (s[0] != 'P' && s[0] != 'B' && s[0] != 'T') {
        return false;
    }
    if (s[1] == '0' && s[2] != '\0') {   /* "P03" ditolak, "P0" lolos */
        return false;
    }
    if (!strtoint(s + 1, &angka)) {      /* "P", "Px", "P-1", overflow ditolak di sini */
        return false;
    }
    hasil->prefix = s[0];
    hasil->angka = angka;
    return true;
}

boolean parseIDPrefix(const char *s, char prefixHarap, ID *hasil) {
    ID temp;
    if (!parseID(s, &temp) || temp.prefix != prefixHarap) {
        return false;
    }
    *hasil = temp;
    return true;
}

boolean isP0(ID id) {
    return id.prefix == 'P' && id.angka == 0;
}

int compareID(ID a, ID b) {
    if (a.prefix != b.prefix) {
        return a.prefix < b.prefix ? -1 : 1;
    }
    if (a.angka != b.angka) {
        return a.angka < b.angka ? -1 : 1;
    }
    return 0;
}

boolean isEqualID(ID a, ID b) {
    return compareID(a, b) == 0;
}

void printID(ID id) {
    printf("%c%d", id.prefix, id.angka);
}

boolean IDtoString(ID id, char *buf, int bufSize) {
    char digit[11];          
    int n = 0;
    int i;
    int nilai = id.angka;
    if (nilai == 0) {
        digit[n++] = '0';
    }
    while (nilai > 0) {      
        digit[n++] = '0' + nilai % 10;
        nilai /= 10;
    }
    if (bufSize < n + 2) {   
        return false;
    }
    buf[0] = id.prefix;
    for (i = 0; i < n; i++) {
        buf[1 + i] = digit[n - 1 - i];
    }
    buf[n + 1] = '\0';
    return true;
}