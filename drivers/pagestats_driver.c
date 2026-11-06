#include "adt/header/sederhana/pagestats.h"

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

/* Mengecek kelima nilai statistik sekaligus */
int sama(const PageStats *s, int pages, int blocks, int checklists, int done, int depth) {
    return getStatsPages(s) == pages
        && getStatsBlocks(s) == blocks
        && getStatsChecklists(s) == checklists
        && getStatsChecklistsDone(s) == done
        && getStatsDepth(s) == depth;
}

/* Statistik satu halaman dengan blok seperti sample P3: CHECK DONE dan CHECK TODO */
void isiSampleP3(PageStats *s) {
    createPageStats(s);
    addBlockToStats(s, true, true);
    addBlockToStats(s, true, false);
}

void test_buat(void) {
    PageStats s;

    printf("== PageStats: buat ==\n");
    createEmptyStats(&s);
    cek("buat kosong: semua 0", sama(&s, 0, 0, 0, 0, 0));

    createPageStats(&s);
    cek("satu halaman: pages 1, sisanya 0", sama(&s, 1, 0, 0, 0, 0));

    isiSampleP3(&s);
    cek("sample P3 (CHECK DONE + CHECK TODO): 1, 2, 2, 1, 0", sama(&s, 1, 2, 2, 1, 0));
}

void test_tambah_blok(void) {
    PageStats s;

    printf("== PageStats: tambah blok ==\n");
    createPageStats(&s);
    cek("tambah blok TEXT berhasil", addBlockToStats(&s, false, false));
    cek("tambah blok TEXT: hanya blok yang naik", sama(&s, 1, 1, 0, 0, 0));

    cek("tambah CHECK TODO berhasil", addBlockToStats(&s, true, false));
    cek("tambah CHECK TODO: blok dan checklist naik", sama(&s, 1, 2, 1, 0, 0));

    cek("tambah CHECK DONE berhasil", addBlockToStats(&s, true, true));
    cek("tambah CHECK DONE: blok, checklist, selesai naik", sama(&s, 1, 3, 2, 1, 0));

    cek("tambah TEXT + DONE ditolak", !addBlockToStats(&s, false, true));
    cek("statistik tidak berubah setelah ditolak", sama(&s, 1, 3, 2, 1, 0));
}

void test_merge(void) {
    PageStats a, b, kosong, ab, ba;

    printf("== PageStats: merge dan lift ==\n");
    isiSampleP3(&a);
    createEmptyStats(&kosong);

    ab = mergeStats(a, kosong);
    cek("merge dengan kosong tidak mengubah apa pun", sama(&ab, 1, 2, 2, 1, 0));
    ab = mergeStats(kosong, a);
    cek("merge kosong dengan X tidak mengubah apa pun", sama(&ab, 1, 2, 2, 1, 0));

    createPageStats(&b);
    addBlockToStats(&b, false, false);
    ab = mergeStats(a, b);
    ba = mergeStats(b, a);
    cek("urutan merge tidak berpengaruh (A+B = B+A)",
        sama(&ab, 2, 3, 2, 1, 0) && sama(&ba, 2, 3, 2, 1, 0));

    createPageStats(&a);
    a = liftStats(liftStats(a));
    cek("lift dua kali: kedalaman 2, hitungan lain tidak berubah", sama(&a, 1, 0, 0, 0, 2));

    createPageStats(&b);
    ab = mergeStats(a, b);
    cek("merge kedalaman 2 dan 0 = 2", getStatsDepth(&ab) == 2);

    createPageStats(&b);
    b = liftStats(b);
    ab = mergeStats(a, b);
    cek("merge kedalaman 2 dan 1 = 2, bukan 3 (jumlah)", getStatsDepth(&ab) == 2);
}

void test_simulasi(void) {
    PageStats p1, p3, p, anak1, anak2;

    printf("== PageStats: simulasi rekursi ==\n");

    /* P1 (1 blok TEXT) punya anak P3 (sample) */
    createPageStats(&p1);
    addBlockToStats(&p1, false, false);
    isiSampleP3(&p3);
    p1 = mergeStats(p1, liftStats(p3));
    cek("simulasi P1 + lift(P3): 2, 3, 2, 1, 1", sama(&p1, 2, 3, 2, 1, 1));

    /* Parent dengan dua anak yang masing-masing kedalaman 0 */
    createPageStats(&p);
    createPageStats(&anak1);
    createPageStats(&anak2);
    p = mergeStats(p, liftStats(anak1));
    p = mergeStats(p, liftStats(anak2));
    cek("dua anak kedalaman 0: parent tetap 1, bukan 2", getStatsDepth(&p) == 1);
    cek("dua anak: pages = 3", getStatsPages(&p) == 3);

    /* P0 -> P1 -> P3 (hubungan P0-P1 dihitung, walaupun P0 tidak dihitung di pages): P0 diperlakukan seperti halaman, pages = 0 */
    createEmptyStats(&p);
    p = mergeStats(p, liftStats(p1));
    cek("P0 -> P1 -> P3: kedalaman 2, pages 2 (P0 tidak dihitung)",
        getStatsDepth(&p) == 2 && getStatsPages(&p) == 2);
}

int main(void) {
    test_buat();
    test_tambah_blok();
    test_merge();
    test_simulasi();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}