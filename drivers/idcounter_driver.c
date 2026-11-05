#include "adt/header/sederhana/idcounter.h"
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

void test_reset(void) {
    IDCounter c;
    ID id;

    printf("== IDCounter: reset ==\n");
    resetCounter(&c);
    cek("reset: 1,1,1,1", getSchemaVersion(&c) == 1 && getNextPage(&c) == 1 && getNextBlock(&c) == 1 && getNextTag(&c) == 1);
    cek("peek P setelah reset = P1", peekID(&c, 'P', &id) && isEqualID(id, createID('P', 1)));
    cek("peek B setelah reset = B1", peekID(&c, 'B', &id) && isEqualID(id, createID('B', 1)));
    cek("peek T setelah reset = T1", peekID(&c, 'T', &id) && isEqualID(id, createID('T', 1)));
}

void test_peek_take(void) {
    IDCounter c;
    ID id;

    printf("== IDCounter: peek dan take ==\n");
    resetCounter(&c);
    peekID(&c, 'P', &id);
    peekID(&c, 'P', &id);
    peekID(&c, 'P', &id);
    cek("peek berkali-kali tidak mengubah counter", getNextPage(&c) == 1);

    cek("take P pertama = P1", takeID(&c, 'P', &id) && isEqualID(id, createID('P', 1)));
    cek("take P kedua = P2", takeID(&c, 'P', &id) && isEqualID(id, createID('P', 2)));
    cek("counter B dan T tidak ikut berubah", getNextBlock(&c) == 1 && getNextTag(&c) == 1);
    cek("counter P sekarang 3", getNextPage(&c) == 3);
}

void test_buat(void) {
    IDCounter c, sentinel;
 
    printf("== IDCounter: buat dari nilai ==\n");
    cek("terima 1,4,4,3", createCounter(1, 4, 4, 3, &c) && getNextPage(&c) == 4 && getNextBlock(&c) == 4 && getNextTag(&c) == 3);
    cek("terima 1,1,1,1 (batas bawah)", createCounter(1, 1, 1, 1, &c) && getNextPage(&c) == 1 && getNextBlock(&c) == 1 && getNextTag(&c) == 1);
 
    createCounter(1, 4, 4, 3, &sentinel);
    cek("tolak schema 2", !createCounter(2, 4, 4, 3, &sentinel));
    cek("tolak schema 0", !createCounter(0, 4, 4, 3, &sentinel));
    cek("tolak next_page_id = 0", !createCounter(1, 0, 4, 3, &sentinel));
    cek("tolak next_block_id = 0", !createCounter(1, 4, 0, 3, &sentinel));
    cek("tolak next_tag_id = 0", !createCounter(1, 4, 4, 0, &sentinel));
    cek("tolak counter negatif", !createCounter(1, 4, -1, 3, &sentinel));
    cek("sentinel tetap utuh setelah gagal", getSchemaVersion(&sentinel) == 1
        && getNextPage(&sentinel) == 4 && getNextBlock(&sentinel) == 4
        && getNextTag(&sentinel) == 3);
}

void test_cek_id(void) {
    IDCounter c;

    printf("== IDCounter: cek ID terhadap counter ==\n");
    createCounter(1, 4, 4, 3, &c);
    cek("P0 gagal (bukan record)", !isIDBelowCounter(&c, createID('P', 0)));
    cek("B0 gagal", !isIDBelowCounter(&c, createID('B', 0)));
    cek("T0 gagal", !isIDBelowCounter(&c, createID('T', 0)));
    cek("P1 lolos (batas bawah)", isIDBelowCounter(&c, createID('P', 1)));
    cek("P3 lolos", isIDBelowCounter(&c, createID('P', 3)));
    cek("P4 gagal (sama dengan counter)", !isIDBelowCounter(&c, createID('P', 4)));
    cek("P10 gagal", !isIDBelowCounter(&c, createID('P', 10)));
    cek("T2 lolos", isIDBelowCounter(&c, createID('T', 2)));
    cek("T3 gagal", !isIDBelowCounter(&c, createID('T', 3)));

    createCounter(1, 10, 1, 1, &c);
    cek("celah ID: counter 10, P3 tetap lolos", isIDBelowCounter(&c, createID('P', 3)));
}

void test_batas(void) {
    IDCounter c;
    ID id;
    ID sentinelID = createID('Z', 99);

    printf("== IDCounter: batas dan prefix salah ==\n");
    createCounter(1, MAX_INT, 1, 1, &c);
    id = sentinelID;
    cek("take saat MAX_INT ditolak", !takeID(&c, 'P', &id));
    cek("counter tidak berubah dan hasil utuh", getNextPage(&c) == MAX_INT && isEqualID(id, sentinelID));

    resetCounter(&c);
    id = sentinelID;
    cek("peek 'Z' ditolak, hasil utuh", !peekID(&c, 'Z', &id) && isEqualID(id, sentinelID));
    cek("take 'Z' ditolak, hasil utuh", !takeID(&c, 'Z', &id) && isEqualID(id, sentinelID));
    cek("cek 'Z' ditolak", !isIDBelowCounter(&c, createID('Z', 1)));
    cek("counter tidak berubah setelah prefix salah", getNextPage(&c) == 1 && getNextBlock(&c) == 1 && getNextTag(&c) == 1);
}

int main(void) {
    test_reset();
    test_peek_take();
    test_buat();
    test_cek_id();
    test_batas();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
