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

/* Menjalankan semua tes dan menampilkan jumlah yang lulus atau gagal. */
int main(void) {
    testListKosong();
    testInsertList();
    testInsertListTolak();
    testClearList();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
