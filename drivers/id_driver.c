#include "adt/header/sederhana/id.h"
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

/* parseID harus berhasil dan menghasilkan prefix dan angka yang diharapkan */
void cek_id_valid(const char *input, char prefix, int angka) {
    ID id = createID('Z', -1);
    int ok = parseID(input, &id);
    if (ok && id.prefix == prefix && id.angka == angka) {
        lulus++;
        printf("[PASS] parseID \"%s\" -> %c%d\n", input, prefix, angka);
    } else {
        gagal++;
        printf("[FAIL] parseID \"%s\" (ok=%d, hasil=%c%d)\n", input, ok, id.prefix, id.angka);
    }
}

/* parseID harus menolak, dan *hasil tidak boleh berubah */
void cek_id_tolak(const char *input) {
    ID id = createID('Z', -1);
    int ok = parseID(input, &id);
    if (!ok && id.prefix == 'Z' && id.angka == -1) {
        lulus++;
        printf("[PASS] parseID \"%s\" ditolak\n", input);
    } else {
        gagal++;
        printf("[FAIL] parseID \"%s\" (ok=%d, hasil=%c%d)\n", input, ok, id.prefix, id.angka);
    }
}

/* true jika input berhasil di-parse DAN hasilnya P0 */
int parse_lalu_p0(const char *input) {
    ID id;
    return parseID(input, &id) && isP0(id);
}

void test_id(void) {
    printf("== ID: valid ==\n");
    cek_id_valid("P0", 'P', 0);
    cek_id_valid("P3", 'P', 3);
    cek_id_valid("P10", 'P', 10);
    cek_id_valid("B1", 'B', 1);
    cek_id_valid("T2", 'T', 2);

    printf("== ID: tidak valid ==\n");
    cek_id_tolak("");
    cek_id_tolak("P");
    cek_id_tolak("X3");
    cek_id_tolak("Pabc");
    cek_id_tolak("P-1");
    cek_id_tolak("P99999999999");
    cek_id_tolak("p3");
    cek_id_tolak("P03");
    cek_id_tolak(" P3");

    printf("== ID: perbandingan ==\n");
    cek("P9 < P10", compareID(createID('P', 9), createID('P', 10)) < 0);
    cek("P10 > P9", compareID(createID('P', 10), createID('P', 9)) > 0);
    cek("P3 == P3 (compareID)", compareID(createID('P', 3), createID('P', 3)) == 0);
    cek("P3 == P3 (isEqualID)", isEqualID(createID('P', 3), createID('P', 3)));
    cek("P3 != B3", !isEqualID(createID('P', 3), createID('B', 3)));

    printf("== ID: cek P0 ==\n");
    cek("P0 -> true", parse_lalu_p0("P0"));
    cek("P00 -> false (ditolak parsing)", !parse_lalu_p0("P00"));
    cek("B0 -> false", !parse_lalu_p0("B0"));
}

void test_id_tostring(void) {
    char buf[12];
    ID id;

    printf("== ID: IDtoString dan parseIDPrefix ==\n");
    cek("IDtoString P3", IDtoString(createID('P', 3), buf, 12) && strequal(buf, "P3"));
    cek("IDtoString P0", IDtoString(createID('P', 0), buf, 12) && strequal(buf, "P0"));
    cek("IDtoString P2147483647",
        IDtoString(createID('P', 2147483647), buf, 12) && strequal(buf, "P2147483647"));
    cek("IDtoString buffer kurang", !IDtoString(createID('P', 123), buf, 4));

    cek("parseIDPrefix cocok", parseIDPrefix("P3", 'P', &id) && id.angka == 3);
    cek("parseIDPrefix \"B3\" ditolak untuk 'P'", !parseIDPrefix("B3", 'P', &id));
}

int main(void) {
    test_id();
    test_id_tostring();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}