#include "adt/header/sederhana/string.h"
#include <stdio.h>

int lulus = 0;
int gagal = 0;

void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

/* Mengisi s dengan n karakter c, lalu '\0' (s harus berukuran >= n + 1) */
void isi(char *s, int n, char c) {
    int i;
    for (i = 0; i < n; i++) {
        s[i] = c;
    }
    s[n] = '\0';
}

/* true jika s berisi tepat n karakter c lalu '\0' */
int utuh(const char *s, int n, char c) {
    int i;
    for (i = 0; i < n; i++) {
        if (s[i] != c) {
            return 0;
        }
    }
    return s[n] == '\0';
}

/* strtoint harus berhasil dan menghasilkan nilai harap */
void cek_valid(const char *nama, const char *input, int harap) {
    int hasil = -1;
    int ok = strtoint(input, &hasil);
    if (ok && hasil == harap) {
        lulus++;
        printf("[PASS] strtoint %s -> %d\n", nama, harap);
    } else {
        gagal++;
        printf("[FAIL] strtoint %s (ok=%d, hasil=%d)\n", nama, ok, hasil);
    }
}

/* strtoint harus menolak, dan *hasil tidak boleh berubah */
void cek_tolak(const char *nama, const char *input) {
    int hasil = -1;
    int ok = strtoint(input, &hasil);
    if (!ok && hasil == -1) {
        lulus++;
        printf("[PASS] strtoint %s ditolak\n", nama);
    } else {
        gagal++;
        printf("[FAIL] strtoint %s (ok=%d, hasil=%d)\n", nama, ok, hasil);
    }
}

void test_strcomp(void) {
    printf("== strcomp ==\n");
    cek("sama -> 0", strcomp("abc", "abc") == 0);
    cek("kosong vs kosong -> 0", strcomp("", "") == 0);
    cek("abc < abd -> negatif", strcomp("abc", "abd") < 0);
    cek("abd > abc -> positif", strcomp("abd", "abc") > 0);
    cek("prefix: ab < abc", strcomp("ab", "abc") < 0);
    cek("prefix: abc > ab", strcomp("abc", "ab") > 0);
    cek("kosong < a", strcomp("", "a") < 0);
    cek("karakter > 127 dianggap unsigned", strcomp("\xE9", "a") > 0);
}

void test_strequal(void) {
    printf("== strequal ==\n");
    cek("sama -> true", strequal("abc", "abc"));
    cek("kosong sama kosong -> true", strequal("", ""));
    cek("beda -> false", !strequal("abc", "abd"));
    cek("prefix -> false", !strequal("ab", "abc"));
}

void test_isstrempty(void) {
    printf("== isstrempty ==\n");
    cek("kosong -> true", isstrempty(""));
    cek("tidak kosong -> false", !isstrempty("a"));
    cek("spasi bukan kosong", !isstrempty(" "));
}

void test_strcopy(void) {
    char dest[MAX_LEN + 1];
    char src[2 * MAX_LEN + 11];

    printf("== strcopy ==\n");

    isi(dest, MAX_LEN, 'x');
    cek("biasa: mengembalikan dest", strcopy(dest, "halo") == dest);
    cek("biasa: isi tersalin", strequal(dest, "halo"));

    cek("kosong: mengembalikan dest", strcopy(dest, "") == dest);
    cek("kosong: dest jadi kosong", isstrempty(dest));

    isi(src, MAX_LEN, 'a');
    cek("panjang MAX_LEN: diterima", strcopy(dest, src) == dest);
    cek("panjang MAX_LEN: isi tersalin", strequal(dest, src));

    isi(dest, MAX_LEN, 'x');
    isi(src, MAX_LEN + 1, 'a');
    cek("panjang MAX_LEN+1: ditolak (NULL)", strcopy(dest, src) == NULL);
    cek("panjang MAX_LEN+1: dest tidak berubah", utuh(dest, MAX_LEN, 'x'));

    isi(src, 2 * MAX_LEN + 10, 'a');
    cek("sangat panjang: ditolak (NULL)", strcopy(dest, src) == NULL);
    cek("sangat panjang: dest tidak berubah", utuh(dest, MAX_LEN, 'x'));
}

void test_tolowerchar(void) {
    printf("== tolowerchar ==\n");
    cek("'A' -> 'a'", tolowerchar('A') == 'a');
    cek("'Z' -> 'z'", tolowerchar('Z') == 'z');
    cek("'a' tidak berubah", tolowerchar('a') == 'a');
    cek("'0' tidak berubah", tolowerchar('0') == '0');
    cek("'_' tidak berubah", tolowerchar('_') == '_');
    cek("' ' tidak berubah", tolowerchar(' ') == ' ');
    cek("'@' (sebelum 'A') tidak berubah", tolowerchar('@') == '@');
    cek("'[' (setelah 'Z') tidak berubah", tolowerchar('[') == '[');
    cek("'\\xE9' tidak berubah", tolowerchar('\xE9') == '\xE9');
}

void test_strcompcase(void) {
    printf("== strcompcase ==\n");
    cek("\"Portal\" dan \"portal\" -> 0", strcompcase("Portal", "portal") == 0);
    cek("\"ABC\" dan \"abc\" -> 0", strcompcase("ABC", "abc") == 0);
    cek("\"apel\" < \"Bola\" (strcomp biasa terbalik)", strcompcase("apel", "Bola") < 0);
    cek("\"Jurnal Anomali\" < \"Portal Kampus\"",
        strcompcase("Jurnal Anomali", "Portal Kampus") < 0);
    cek("\"Portal Kampus\" < \"Rencana Mebel\"",
        strcompcase("Portal Kampus", "Rencana Mebel") < 0);
    cek("\"a\" < \"AB\" (lebih pendek duluan)", strcompcase("a", "AB") < 0);
    cek("\"\" < \"a\"", strcompcase("", "a") < 0);
    cek("\"_x\" < \"Ax\" ('_'=95 < 'a'=97, kunci arah pengecilan)", strcompcase("_x", "Ax") < 0);
    cek("\"Ax\" > \"_x\" (dibalik)", strcompcase("Ax", "_x") > 0);
    cek("\"[x\" < \"Ax\" ('['=91 < 'a'=97)", strcompcase("[x", "Ax") < 0);
    cek("\"`x\" < \"Ax\" ('`'=96 < 'a'=97)", strcompcase("`x", "Ax") < 0);
    cek("\"\" dan \"\" -> 0", strcompcase("", "") == 0);
    cek("argumen dibalik: \"b\" dan \"A\" positif", strcompcase("b", "A") > 0);
}

void test_strtoint(void) {
    printf("== strtoint ==\n");
    cek_valid("\"0\"", "0", 0);
    cek_valid("\"7\"", "7", 7);
    cek_valid("\"123\"", "123", 123);
    cek_valid("\"007\" (nol di depan)", "007", 7);
    cek_valid("\"2147483647\" (MAX_INT)", "2147483647", 2147483647);

    cek_tolak("string kosong", "");
    cek_tolak("\"12a\"", "12a");
    cek_tolak("\"a12\"", "a12");
    cek_tolak("\"1 2\"", "1 2");
    cek_tolak("\"-5\"", "-5");
    cek_tolak("\"+5\"", "+5");
    cek_tolak("\" 5\" (spasi di depan)", " 5");
    cek_tolak("\"5\\n\" (newline di belakang)", "5\n");
    cek_tolak("\"2147483648\" (MAX_INT + 1)", "2147483648");
    cek_tolak("\"2147483650\"", "2147483650");
    cek_tolak("\"99999999999\"", "99999999999");
}

void test_strcontainscase(void) {
    printf("== strcontainscase ==\n");
    cek("\"Portal Kampus\" berisi \"PORTAL\"", strcontainscase("Portal Kampus", "PORTAL"));
    cek("\"Portal Kampus\" berisi \"kampus\"", strcontainscase("Portal Kampus", "kampus"));
    cek("\"Portal Kampus\" berisi \"tal ka\" (tengah, ada spasi)",
        strcontainscase("Portal Kampus", "tal ka"));
    cek("\"Portal Kampus\" berisi \"Portal Kampus\" (seluruhnya)",
        strcontainscase("Portal Kampus", "Portal Kampus"));

    cek("\"Portal Kampus\" tidak berisi \"Mebel\"", !strcontainscase("Portal Kampus", "Mebel"));
    cek("\"Portal Kampus\" tidak berisi \"Portal Kampus!\" (needle lebih panjang)",
        !strcontainscase("Portal Kampus", "Portal Kampus!"));

    cek("\"aaab\" berisi \"aab\" (pencocokan ulang)", strcontainscase("aaab", "aab"));
    cek("\"ababc\" berisi \"abc\" (pencocokan ulang)", strcontainscase("ababc", "abc"));

    cek("\"abc\" berisi \"\"", strcontainscase("abc", ""));
    cek("\"\" berisi \"\"", strcontainscase("", ""));
    cek("\"\" tidak berisi \"a\"", !strcontainscase("", "a"));

    cek("\"halo dunia\" berisi \"NIA\" (di akhir)", strcontainscase("halo dunia", "NIA"));
}

void test_isstrblank(void) {
    printf("== isstrblank ==\n");
    cek("kosong -> true", isstrblank(""));
    cek("satu spasi -> true", isstrblank(" "));
    cek("hanya spasi -> true", isstrblank("   "));
    cek("hanya tab -> true", isstrblank("\t"));
    cek("campuran spasi dan tab -> true", isstrblank(" \t "));
    cek("ada huruf -> false", !isstrblank("a"));
    cek("huruf diapit spasi -> false", !isstrblank(" a "));
    cek("tab lalu huruf -> false", !isstrblank("\ta"));
    cek("newline bukan blank -> false", !isstrblank("\n"));
    cek("beda dengan isstrempty: \"   \"", isstrblank("   ") && !isstrempty("   "));
}

void test_strhasnewline(void) {
    printf("== strhasnewline ==\n");
    cek("kosong -> false", !strhasnewline(""));
    cek("tanpa newline -> false", !strhasnewline("halo dunia"));
    cek("newline saja -> true", strhasnewline("\n"));
    cek("newline di akhir (sisa fgets) -> true", strhasnewline("halo\n"));
    cek("newline di tengah -> true", strhasnewline("a\nb"));
    cek("newline di awal -> true", strhasnewline("\nabc"));
    cek("tab bukan newline -> false", !strhasnewline("\t"));
    cek("carriage return bukan newline -> false", !strhasnewline("\r"));
}

void test_strlength(void) {
    char buf[2 * MAX_LEN + 11];

    printf("== strlength ==\n");
    cek("kosong -> 0", strlength("") == 0);
    cek("satu karakter -> 1", strlength("a") == 1);
    cek("halo -> 4", strlength("halo") == 4);
    cek("spasi dihitung", strlength("a b") == 3);
    cek("hanya spasi", strlength("   ") == 3);
    cek("berhenti di '\\0' pertama", strlength("ab\0cd") == 2);
    cek("karakter > 127 dihitung", strlength("\xE9\xE9") == 2);

    isi(buf, MAX_LEN, 'a');
    cek("panjang MAX_LEN", strlength(buf) == MAX_LEN);
    isi(buf, MAX_LEN + 1, 'a');
    cek("panjang MAX_LEN+1", strlength(buf) == MAX_LEN + 1);
    isi(buf, 2 * MAX_LEN + 10, 'a');
    cek("sangat panjang", strlength(buf) == 2 * MAX_LEN + 10);
}

int main(void) {
    test_strcomp();
    test_strequal();
    test_isstrempty();
    test_strlength();
    test_strcopy();
    test_strtoint();
    test_tolowerchar();
    test_strcompcase();
    test_strcontainscase();
    test_isstrblank();
    test_strhasnewline();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
