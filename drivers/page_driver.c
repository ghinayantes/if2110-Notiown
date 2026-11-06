#include "adt/header/sederhana/page.h"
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

/* Page berisi nilai penanda, untuk mengecek tidak ada yang berubah saat gagal */
void isiSentinel(Page *p) {
    p->pageId = createID('P', 999);
    p->parentId = createID('P', 998);
    strcopy(p->title, "sentinel");
}

int sentinelUtuh(const Page *p) {
    return isEqualID(p->pageId, createID('P', 999))
        && isEqualID(p->parentId, createID('P', 998))
        && strequal(p->title, "sentinel");
}

/* createPage harus berhasil dan semua selektor sesuai */
void cek_buat_valid(const char *nama, ID pageId, ID parentId, const char *title) {
    Page p;
    int ok = createPage(pageId, parentId, title, &p);
    cek(nama, ok
        && isEqualID(getPageId(&p), pageId)
        && isEqualID(getParentId(&p), parentId)
        && strequal(getPageTitle(&p), title));
}

/* createPage harus menolak, dan Page tidak boleh berubah */
void cek_buat_tolak(const char *nama, ID pageId, ID parentId, const char *title) {
    Page p;
    int ok;
    isiSentinel(&p);
    ok = createPage(pageId, parentId, title, &p);
    cek(nama, !ok && sentinelUtuh(&p));
}

void test_buat(void) {
    char buf[MAX_LEN + 2];
    Page a, b;

    printf("== Page: buat ==\n");
    cek_buat_valid("valid: P1, parent P0, \"Jurnal Anomali\"",
                   createID('P', 1), createID('P', 0), "Jurnal Anomali");

    cek_buat_tolak("tolak judul kosong", createID('P', 1), createID('P', 0), "");
    cek_buat_tolak("tolak judul spasi saja", createID('P', 1), createID('P', 0), "   ");
    cek_buat_tolak("tolak judul tab saja", createID('P', 1), createID('P', 0), "\t");
    cek_buat_tolak("tolak judul berisi newline", createID('P', 1), createID('P', 0), "baris1\nbaris2");
    cek_buat_tolak("tolak judul newline di akhir", createID('P', 1), createID('P', 0), "Judul\n");
    cek_buat_tolak("tolak judul newline saja", createID('P', 1), createID('P', 0), "\n");
    isi(buf, MAX_LEN + 1, 'a');
    cek_buat_tolak("tolak judul 257 karakter", createID('P', 1), createID('P', 0), buf);
    cek_buat_tolak("tolak pageId P0", createID('P', 0), createID('P', 0), "Judul");
    cek_buat_tolak("tolak pageId P-1", createID('P', -1), createID('P', 0), "Judul");
    cek_buat_tolak("tolak pageId B1", createID('B', 1), createID('P', 0), "Judul");
    cek_buat_tolak("tolak parent T1", createID('P', 1), createID('T', 1), "Judul");
    cek_buat_tolak("tolak parent P-1", createID('P', 1), createID('P', -1), "Judul");

    cek_buat_valid("terima judul dengan koma dan tanda petik",
                   createID('P', 2), createID('P', 1), "Catatan, \"Portal Timur\"");
    isi(buf, MAX_LEN, 'a');
    cek_buat_valid("terima judul tepat 256 karakter",
                   createID('P', 3), createID('P', 1), buf);

    cek("dua Page judul sama boleh",
        createPage(createID('P', 4), createID('P', 0), "Sama", &a)
        && createPage(createID('P', 5), createID('P', 0), "Sama", &b)
        && strequal(getPageTitle(&a), getPageTitle(&b))
        && !isEqualID(getPageId(&a), getPageId(&b)));
}

void test_judul_valid(void) {
    printf("== Page: isTitleValid ==\n");
    cek("judul normal lolos", isTitleValid("Jurnal Anomali"));
    cek("judul berisi newline ditolak", !isTitleValid("a\nb"));
    cek("judul blank ditolak", !isTitleValid("  \t "));
}

void test_ganti_judul(void) {
    char buf[MAX_LEN + 2];
    Page p;

    printf("== Page: ganti judul ==\n");
    createPage(createID('P', 1), createID('P', 0), "Judul Lama", &p);

    cek("ganti judul valid: berhasil", setPageTitle(&p, "Judul Baru"));
    cek("ganti judul valid: judul berubah", strequal(getPageTitle(&p), "Judul Baru"));

    cek("ganti judul kosong ditolak", !setPageTitle(&p, ""));
    cek("ganti judul spasi saja ditolak", !setPageTitle(&p, "   "));
    isi(buf, MAX_LEN + 1, 'a');
    cek("ganti judul 257 karakter ditolak", !setPageTitle(&p, buf));
    cek("ganti judul berisi newline ditolak", !setPageTitle(&p, "a\nb"));
    cek("ganti judul newline di akhir ditolak", !setPageTitle(&p, "Judul\n"));
    cek("judul lama tetap setelah gagal", strequal(getPageTitle(&p), "Judul Baru"));
}

void test_ganti_parent(void) {
    Page p;

    printf("== Page: ganti parent ==\n");
    createPage(createID('P', 3), createID('P', 0), "Halaman", &p);

    cek("ganti parent ke diri sendiri (P3 ke P3) ditolak",
        !setPageParent(&p, createID('P', 3)));
    cek("parent lama tetap setelah gagal", isEqualID(getParentId(&p), createID('P', 0)));

    cek("ganti parent B1 ditolak", !setPageParent(&p, createID('B', 1)));
    cek("parent lama tetap setelah B1 ditolak", isEqualID(getParentId(&p), createID('P', 0)));

    cek("ganti parent P-1 ditolak", !setPageParent(&p, createID('P', -1)));
    cek("parent lama tetap setelah P-1 ditolak", isEqualID(getParentId(&p), createID('P', 0)));

    cek("ganti parent P5 diterima", setPageParent(&p, createID('P', 5)));
    cek("parent berubah jadi P5", isEqualID(getParentId(&p), createID('P', 5)));

    cek("ganti parent P0 diterima", setPageParent(&p, createID('P', 0)));
    cek("pageId tidak ikut berubah", isEqualID(getPageId(&p), createID('P', 3)));
}

int main(void) {
    test_buat();
    test_judul_valid();
    test_ganti_judul();
    test_ganti_parent();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}