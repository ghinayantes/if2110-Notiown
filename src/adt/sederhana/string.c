#include "adt/header/sederhana/string.h"

#include <stdio.h>

char *strcopy(char *dest, const char *src) {
    char *temp = dest;
    const char *p = src;
    int n = 0;
    while (n <= MAX_LEN && *p != '\0') {   
        p++;
        n++;
    }
    if (n > MAX_LEN) {
        return NULL;
    }
    while ((*dest++ = *src++) != '\0');    
    return temp;
}
/* referensi: https://stackoverflow.com/questions/14476627/strcpy-implementation-in-c */

int strcomp(const char *str1, const char *str2) {
    while (*str1 != '\0' && *str1 == *str2) {
        str1++;
        str2++;
    }
    return *(const unsigned char *)str1 - *(const unsigned char *)str2;
}
/* referensi: https://en.wikibooks.org/wiki/C_programming/String_manipulation */

int strlength(const char *str) {
    int n = 0;
    while (str[n] != '\0') {
        n++;
    }
    return n;
}

boolean strequal(const char *str1, const char *str2) {
    return strcomp(str1, str2) == 0;
}

boolean isstrempty(const char *str) {
    return (*str == '\0');
}

boolean strtoint(const char *s, int *hasil) {
    int nilai = 0;
    int digit;
    if (*s == '\0') {
        return false;
    }
    while (*s != '\0') {
        if (*s < '0' || *s > '9') {
            return false;
        }
        digit = *s - '0';
        if (nilai > (MAX_INT - digit) / 10) {   
            return false;
        }
        nilai = nilai * 10 + digit;
        s++;
    }
    *hasil = nilai;
    return true;
}

/* referensi: https://www.geeksforgeeks.org/c/c-atoi-function/*/

boolean isstrblank(const char *str) {
    while (*str != '\0') {
        if (*str != ' ' && *str != '\t') {
            return false;
        }
        str++;
    }
    return true;
}

boolean strhasnewline(const char *str) {
    while (*str != '\0') {
        if (*str == '\n') {
            return true;
        }
        str++;
    }
    return false;
}
