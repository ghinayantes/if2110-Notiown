#include "adt/header/linkedlist/linkedlist.h"
#include <stdio.h>


struct Block {
    int penanda;
};

static int lulus = 0;
static int gagal = 0;

/* Menampilkan PASS/FAIL dan menghitung hasil pengujian. */
static void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

/* true jika list berisi tepat n referensi blok sesuai urutan harap. */
static boolean urutanSesuai(LinkedList list, struct Block *harap[], int n) {
    const LinkedListNode *node = list.first;
    int i;

    for (i = 0; i < n; i++) {
        if (node == NULL || node->block != harap[i]) {
            return false;
        }
        node = node->next;
    }
    return node == NULL;
}

/* Mengecek inisialisasi, status kosong, dan panjang list kosong. */
static void testListKosong(void) {
    LinkedList list;

    printf("== list kosong ==\n");
    createList(&list);
    cek("createList: first menjadi NULL", list.first == NULL);
    cek("isListEmpty: kosong -> true", isListEmpty(list));
    cek("listLength: kosong -> 0", listLength(list) == 0);
    createList(&list);
    cek("inisialisasi ulang list kosong", list.first == NULL);
}

/* Mengecek penyisipan di awal, tengah, dan akhir beserta urutan blok. */
static void testInsertList(void) {
    LinkedList list;
    struct Block b1 = {1}, b2 = {2}, b3 = {3}, b4 = {4};
    struct Block *satu[] = {&b1};
    struct Block *dua[] = {&b2, &b1};
    struct Block *tiga[] = {&b2, &b1, &b3};
    struct Block *empat[] = {&b2, &b4, &b1, &b3};

    printf("== insertList ==\n");
    createList(&list);
    cek("sisip ke list kosong", insertList(&list, &b1, 1));
    cek("urutan: B1", urutanSesuai(list, satu, 1));
    cek("sisip di awal", insertList(&list, &b2, 1));
    cek("urutan: B2, B1", urutanSesuai(list, dua, 2));
    cek("sisip di akhir", insertList(&list, &b3, 3));
    cek("urutan: B2, B1, B3", urutanSesuai(list, tiga, 3));
    cek("sisip di tengah", insertList(&list, &b4, 2));
    cek("urutan: B2, B4, B1, B3", urutanSesuai(list, empat, 4));
    cek("list berisi -> tidak kosong", !isListEmpty(list));
    cek("panjang setelah empat penyisipan -> 4", listLength(list) == 4);
    clearList(&list);
    cek("seluruh node dibersihkan", list.first == NULL);
}

/* Mengecek masukan tidak valid ditolak tanpa mengubah list. */
static void testInsertListTolak(void) {
    LinkedList list;
    LinkedListNode *first;
    struct Block b1 = {1}, b2 = {2};
    struct Block *harap[] = {&b1};

    printf("== insertList: masukan tidak valid ==\n");
    createList(&list);
    cek("kosong: posisi 0 ditolak", !insertList(&list, &b1, 0));
    cek("kosong: posisi 2 ditolak", !insertList(&list, &b1, 2));
    cek("kosong: blok NULL ditolak", !insertList(&list, NULL, 1));
    cek("list tetap kosong", isListEmpty(list));

    cek("siapkan satu blok", insertList(&list, &b1, 1));
    first = list.first;
    cek("posisi negatif ditolak", !insertList(&list, &b2, -1));
    cek("posisi n+2 ditolak", !insertList(&list, &b2, 3));
    cek("posisi sangat besar ditolak", !insertList(&list, &b2, 2147483647));
    cek("blok NULL pada list berisi ditolak", !insertList(&list, NULL, 1));
    cek("list tidak berubah setelah penolakan",
        list.first == first && urutanSesuai(list, harap, 1) && listLength(list) == 1);
    clearList(&list);
}

/* Mengecek pembersihan node dan penggunaan kembali list tanpa menghapus data blok. */
static void testClearList(void) {
    LinkedList list;
    struct Block blok = {7};

    printf("== clearList ==\n");
    createList(&list);
    clearList(&list);
    clearList(&list);
    cek("membersihkan list kosong berulang aman", isListEmpty(list));
    cek("sisip satu blok", insertList(&list, &blok, 1));
    clearList(&list);
    cek("satu node dibersihkan", isListEmpty(list) && listLength(list) == 0);
    cek("data blok tidak dibebaskan atau diubah", blok.penanda == 7);
    cek("list dapat dipakai kembali", insertList(&list, &blok, 1));
    clearList(&list);
    cek("list kembali kosong", list.first == NULL);
}

/* Mengecek hapus tengah, akhir, awal, dan satu-satunya node. */
static void testDeleteList(void) {
    LinkedList list;
    struct Block b1 = {1}, b2 = {2}, b3 = {3}, b4 = {4};
    struct Block *hasil = NULL;
    struct Block *tiga[] = {&b1, &b3, &b4};
    struct Block *dua[] = {&b1, &b3};
    struct Block *satu[] = {&b3};

    printf("== deleteList ==\n");
    createList(&list);
    cek("siapkan empat blok", insertList(&list, &b1, 1) && insertList(&list, &b2, 2)
        && insertList(&list, &b3, 3) && insertList(&list, &b4, 4));
    cek("hapus tengah mengembalikan B2", deleteList(&list, 2, &hasil) && hasil == &b2);
    cek("urutan setelah hapus tengah", urutanSesuai(list, tiga, 3));
    cek("hapus akhir mengembalikan B4", deleteList(&list, 3, &hasil) && hasil == &b4);
    cek("urutan setelah hapus akhir", urutanSesuai(list, dua, 2));
    cek("hapus awal mengembalikan B1", deleteList(&list, 1, &hasil) && hasil == &b1);
    cek("urutan setelah hapus awal", urutanSesuai(list, satu, 1));
    cek("hapus satu-satunya node", deleteList(&list, 1, &hasil) && hasil == &b3);
    cek("list kosong setelah semua node dihapus", isListEmpty(list) && listLength(list) == 0);
    cek("data blok tetap utuh", b1.penanda == 1 && b2.penanda == 2
        && b3.penanda == 3 && b4.penanda == 4);
    clearList(&list);
}

/* Mengecek penghapusan tidak valid menjaga list dan variabel keluaran. */
static void testDeleteListTolak(void) {
    LinkedList list;
    struct Block blok = {1}, penanda = {9};
    struct Block *hasil = &penanda;
    struct Block *harap[] = {&blok};

    printf("== deleteList: masukan tidak valid ==\n");
    createList(&list);
    cek("hapus dari list kosong ditolak", !deleteList(&list, 1, &hasil));
    cek("list kosong dan keluaran tetap", isListEmpty(list) && hasil == &penanda);
    cek("siapkan satu blok", insertList(&list, &blok, 1));
    cek("posisi 0 ditolak", !deleteList(&list, 0, &hasil));
    cek("posisi negatif ditolak", !deleteList(&list, -1, &hasil));
    cek("posisi n+1 ditolak", !deleteList(&list, 2, &hasil));
    cek("posisi sangat besar ditolak", !deleteList(&list, 2147483647, &hasil));
    cek("variabel keluaran NULL ditolak", !deleteList(&list, 1, NULL));
    cek("list dan keluaran tidak berubah", urutanSesuai(list, harap, 1)
        && listLength(list) == 1 && hasil == &penanda);
    clearList(&list);
}

/* Mengecek pindah kedua arah, posisi sama, serta data dan jumlah node tetap. */
static void testMoveList(void) {
    LinkedList list;
    LinkedListNode *first;
    struct Block b1 = {1}, b2 = {2}, b3 = {3}, b4 = {4};
    struct Block *awal[] = {&b1, &b2, &b3, &b4};
    struct Block *keAkhir[] = {&b2, &b3, &b4, &b1};
    struct Block *tengah[] = {&b1, &b3, &b2, &b4};

    printf("== moveList ==\n");
    createList(&list);
    cek("siapkan empat blok", insertList(&list, &b1, 1) && insertList(&list, &b2, 2)
        && insertList(&list, &b3, 3) && insertList(&list, &b4, 4));
    first = list.first;
    cek("pindah awal ke akhir", moveList(&list, 1, 4));
    cek("urutan: B2, B3, B4, B1", urutanSesuai(list, keAkhir, 4));
    cek("pindah akhir ke awal", moveList(&list, 4, 1));
    cek("urutan kembali seperti awal", urutanSesuai(list, awal, 4));
    cek("node awal tetap node yang sama", list.first == first);
    cek("pindah tengah ke kanan", moveList(&list, 2, 3));
    cek("posisi akhir: B1, B3, B2, B4", urutanSesuai(list, tengah, 4));
    cek("pindah tengah ke kiri", moveList(&list, 3, 2));
    cek("urutan kembali seperti awal", urutanSesuai(list, awal, 4));
    cek("pindah ke posisi sama berhasil", moveList(&list, 2, 2));
    cek("posisi sama tidak mengubah urutan", urutanSesuai(list, awal, 4));
    cek("jumlah node tetap empat", listLength(list) == 4);
    cek("data blok tidak berubah", b1.penanda == 1 && b2.penanda == 2
        && b3.penanda == 3 && b4.penanda == 4);
    clearList(&list);
}

/* Mengecek posisi pindah tidak valid ditolak tanpa mengubah list. */
static void testMoveListTolak(void) {
    LinkedList list;
    LinkedListNode *first;
    struct Block blok = {1};
    struct Block *harap[] = {&blok};

    printf("== moveList: masukan tidak valid ==\n");
    createList(&list);
    cek("pindah pada list kosong ditolak", !moveList(&list, 1, 1));
    cek("list tetap kosong", isListEmpty(list));
    cek("siapkan satu blok", insertList(&list, &blok, 1));
    first = list.first;
    cek("satu node ke posisi sama berhasil", moveList(&list, 1, 1));
    cek("asal 0 ditolak", !moveList(&list, 0, 1));
    cek("asal negatif ditolak", !moveList(&list, -1, 1));
    cek("asal di luar list ditolak", !moveList(&list, 2, 1));
    cek("tujuan 0 ditolak", !moveList(&list, 1, 0));
    cek("tujuan negatif ditolak", !moveList(&list, 1, -1));
    cek("tujuan di luar list ditolak", !moveList(&list, 1, 2));
    cek("list tidak berubah setelah penolakan", list.first == first
        && urutanSesuai(list, harap, 1) && listLength(list) == 1);
    clearList(&list);
}

/* Menjalankan semua tes dan menampilkan jumlah yang lulus atau gagal. */
int main(void) {
    testListKosong();
    testInsertList();
    testInsertListTolak();
    testClearList();
    testDeleteList();
    testDeleteListTolak();
    testMoveList();
    testMoveListTolak();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
