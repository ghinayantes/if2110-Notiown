#include "adt/header/multilist/multilist.h"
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

/* Persiapan tes yang gagal dicatat sebagai FAIL, yang berhasil tidak dicetak */
void setup(int ok) {
    if (!ok) {
        gagal++;
        printf("[FAIL] persiapan tes gagal\n");
    }
}

ID idP(int n) {
    return createID('P', n);
}

ID idT(int n) {
    return createID('T', n);
}

int hitungHalaman(const Multilist *m) {
    const MultilistPage *ph;
    int n = 0;
    for (ph = getFirstPageHeader(m); ph != NULL; ph = getNextPageHeader(ph)) {
        n++;
    }
    return n;
}

int hitungTag(const Multilist *m) {
    const MultilistTag *th;
    int n = 0;
    for (th = getFirstTagHeader(m); th != NULL; th = getNextTagHeader(th)) {
        n++;
    }
    return n;
}

/* Jumlah relasi, dihitung lewat rantai halaman */
int hitungRelasi(const Multilist *m) {
    const MultilistPage *ph;
    const MultilistRelation *r;
    int n = 0;
    for (ph = getFirstPageHeader(m); ph != NULL; ph = getNextPageHeader(ph)) {
        for (r = getFirstRelationOfPage(ph); r != NULL; r = getNextRelationInPage(r)) {
            n++;
        }
    }
    return n;
}

/* Angka ID semua header halaman, berurutan, harus sama dengan harap */
int headerPageSama(const Multilist *m, const int *harap, int n) {
    const MultilistPage *ph = getFirstPageHeader(m);
    int i;
    for (i = 0; i < n; i++) {
        if (ph == NULL || getPageHeaderId(ph).angka != harap[i]) {
            return 0;
        }
        ph = getNextPageHeader(ph);
    }
    return ph == NULL;
}

int headerTagSama(const Multilist *m, const int *harap, int n) {
    const MultilistTag *th = getFirstTagHeader(m);
    int i;
    for (i = 0; i < n; i++) {
        if (th == NULL || getTagHeaderId(th).angka != harap[i]) {
            return 0;
        }
        th = getNextTagHeader(th);
    }
    return th == NULL;
}

/* Rantai halaman pageAngka berisi tepat tag-tag harap (berurutan) */
int rantaiPageSama(const Multilist *m, int pageAngka, const int *harap, int n) {
    const MultilistPage *ph = findPageHeader(m, idP(pageAngka));
    const MultilistRelation *r;
    int i;
    if (ph == NULL) {
        return 0;
    }
    r = getFirstRelationOfPage(ph);
    for (i = 0; i < n; i++) {
        if (r == NULL || getRelationTagId(r).angka != harap[i]) {
            return 0;
        }
        r = getNextRelationInPage(r);
    }
    return r == NULL;
}

/* Rantai tag tagAngka berisi tepat halaman-halaman harap (berurutan) */
int rantaiTagSama(const Multilist *m, int tagAngka, const int *harap, int n) {
    const MultilistTag *th = findTagHeader(m, idT(tagAngka));
    const MultilistRelation *r;
    int i;
    if (th == NULL) {
        return 0;
    }
    r = getFirstRelationOfTag(th);
    for (i = 0; i < n; i++) {
        if (r == NULL || getRelationPageId(r).angka != harap[i]) {
            return 0;
        }
        r = getNextRelationInTag(r);
    }
    return r == NULL;
}

/* Rantai tag untuk tag 1..nTag semuanya berisi tepat halaman-halaman harap */
int semuaRantaiTagSama(const Multilist *m, int nTag, const int *harap, int n) {
    int t;
    for (t = 1; t <= nTag; t++) {
        if (!rantaiTagSama(m, t, harap, n)) {
            return 0;
        }
    }
    return 1;
}

/* Rantai halaman untuk halaman 1..nPage semuanya berisi tepat tag-tag harap */
int semuaRantaiPageSama(const Multilist *m, int nPage, const int *harap, int n) {
    int p;
    for (p = 1; p <= nPage; p++) {
        if (!rantaiPageSama(m, p, harap, n)) {
            return 0;
        }
    }
    return 1;
}

int adaDiRantaiTag(const MultilistTag *th, const MultilistRelation *target) {
    const MultilistRelation *r;
    for (r = getFirstRelationOfTag(th); r != NULL; r = getNextRelationInTag(r)) {
        if (r == target) {
            return 1;
        }
    }
    return 0;
}

int adaDiRantaiPage(const MultilistPage *ph, const MultilistRelation *target) {
    const MultilistRelation *r;
    for (r = getFirstRelationOfPage(ph); r != NULL; r = getNextRelationInPage(r)) {
        if (r == target) {
            return 1;
        }
    }
    return 0;
}

/* Memeriksa invarian: header dan rantai terurut, prefix benar, kedua rantai
   sinkron (node yang sama ada di dua rantai), dan jumlah relasi dari sisi
   halaman sama dengan dari sisi tag. Kerusakan seperti ini bukan error
   memori, jadi ASan tidak akan menangkapnya */
int invarianOk(const Multilist *m) {
    const MultilistPage *ph;
    const MultilistTag *th;
    const MultilistRelation *r;
    ID id, rp, rt;
    int prev, prevRel;
    int totalPage = 0;
    int totalTag = 0;

    prev = 0;
    for (ph = getFirstPageHeader(m); ph != NULL; ph = getNextPageHeader(ph)) {
        id = getPageHeaderId(ph);
        if (id.prefix != 'P' || id.angka <= prev) {
            return 0;
        }
        prev = id.angka;
        prevRel = 0;
        for (r = getFirstRelationOfPage(ph); r != NULL; r = getNextRelationInPage(r)) {
            rp = getRelationPageId(r);
            rt = getRelationTagId(r);
            if (!isEqualID(rp, id)) {
                return 0;
            }
            if (rt.prefix != 'T' || rt.angka <= prevRel) {
                return 0;
            }
            prevRel = rt.angka;
            th = findTagHeader(m, rt);
            if (th == NULL || !adaDiRantaiTag(th, r)) {
                return 0;
            }
            totalPage++;
        }
    }

    prev = 0;
    for (th = getFirstTagHeader(m); th != NULL; th = getNextTagHeader(th)) {
        id = getTagHeaderId(th);
        if (id.prefix != 'T' || id.angka <= prev) {
            return 0;
        }
        prev = id.angka;
        prevRel = 0;
        for (r = getFirstRelationOfTag(th); r != NULL; r = getNextRelationInTag(r)) {
            rp = getRelationPageId(r);
            rt = getRelationTagId(r);
            if (!isEqualID(rt, id)) {
                return 0;
            }
            if (rp.prefix != 'P' || rp.angka <= prevRel) {
                return 0;
            }
            prevRel = rp.angka;
            ph = findPageHeader(m, rp);
            if (ph == NULL || !adaDiRantaiPage(ph, r)) {
                return 0;
            }
            totalTag++;
        }
    }
    return totalPage == totalTag;
}

/* Multilist punya tepat hal halaman, tag tag, dan rel relasi, dan invarian utuh.
   Dipakai setelah operasi pengubah, terutama yang seharusnya gagal */
int utuh(const Multilist *m, int hal, int tag, int rel) {
    return hitungHalaman(m) == hal
        && hitungTag(m) == tag
        && hitungRelasi(m) == rel
        && invarianOk(m);
}

/* Mendaftarkan P1..PnP dan T1..TnT */
int daftarkan(Multilist *m, int nP, int nT) {
    int i;
    int ok = 1;
    for (i = 1; i <= nP; i++) {
        ok = addPageHeader(m, idP(i)) && ok;
    }
    for (i = 1; i <= nT; i++) {
        ok = addTagHeader(m, idT(i)) && ok;
    }
    return ok;
}

/* Data sample F07: P1-T1, P2-T2, P3-T1, dengan P1..P3 dan T1..T2 terdaftar */
int siapkanSample(Multilist *m) {
    return daftarkan(m, 3, 2)
        && addRelation(m, idP(1), idT(1))
        && addRelation(m, idP(2), idT(2))
        && addRelation(m, idP(3), idT(1));
}

/* n halaman dan n tag, semua pasangan terpasang (n*n relasi) */
int siapkanGrid(Multilist *m, int n) {
    int p, t;
    int ok = daftarkan(m, n, n);
    for (p = 1; p <= n; p++) {
        for (t = 1; t <= n; t++) {
            ok = addRelation(m, idP(p), idT(t)) && ok;
        }
    }
    return ok;
}

void test_header(void) {
    Multilist m;
    int hp[] = {1, 2, 3};
    int ht[] = {1, 2, 3};

    printf("== Multilist: header ==\n");
    createMultilist(&m);
    cek("baru dibuat: kosong", isMultilistEmpty(&m));
    cek("baru dibuat: tidak ada header",
        getFirstPageHeader(&m) == NULL && getFirstTagHeader(&m) == NULL);

    cek("P0 ditolak", !addPageHeader(&m, idP(0)));
    cek("P-1 ditolak", !addPageHeader(&m, idP(-1)));
    cek("T0 ditolak", !addTagHeader(&m, idT(0)));
    cek("T-1 ditolak", !addTagHeader(&m, idT(-1)));
    cek("setelah semua penolakan: masih kosong", isMultilistEmpty(&m) && utuh(&m, 0, 0, 0));

    cek("daftar P3", addPageHeader(&m, idP(3)));
    cek("daftar P1", addPageHeader(&m, idP(1)));
    cek("daftar P2", addPageHeader(&m, idP(2)));
    cek("header halaman terurut walau disisipkan acak", headerPageSama(&m, hp, 3));
    cek("P2 duplikat ditolak", !addPageHeader(&m, idP(2)));
    cek("setelah duplikat: tetap 3 header halaman", headerPageSama(&m, hp, 3));

    cek("daftar T2", addTagHeader(&m, idT(2)));
    cek("daftar T3", addTagHeader(&m, idT(3)));
    cek("daftar T1", addTagHeader(&m, idT(1)));
    cek("header tag terurut walau disisipkan acak", headerTagSama(&m, ht, 3));
    cek("T3 duplikat ditolak", !addTagHeader(&m, idT(3)));
    cek("setelah duplikat: tetap 3 header tag", headerTagSama(&m, ht, 3));

    cek("tidak kosong setelah ada header", !isMultilistEmpty(&m));
    cek("findPageHeader P2 ditemukan",
        findPageHeader(&m, idP(2)) != NULL
        && isEqualID(getPageHeaderId(findPageHeader(&m, idP(2))), idP(2)));
    cek("findTagHeader T3 ditemukan",
        findTagHeader(&m, idT(3)) != NULL
        && isEqualID(getTagHeaderId(findTagHeader(&m, idT(3))), idT(3)));
    cek("findPageHeader P9 tidak ada", findPageHeader(&m, idP(9)) == NULL);
    cek("findTagHeader T9 tidak ada", findTagHeader(&m, idT(9)) == NULL);
    cek("utuh: 3 halaman, 3 tag, 0 relasi", utuh(&m, 3, 3, 0));

    clearMultilist(&m);
}

void test_pasang(void) {
    Multilist m;
    int a1[] = {1};
    int a13[] = {1, 3};
    int a123[] = {1, 2, 3};

    printf("== Multilist: pasang relasi ==\n");
    createMultilist(&m);
    setup(daftarkan(&m, 3, 3));

    cek("pasang P1-T1 berhasil", addRelation(&m, idP(1), idT(1)));
    cek("hasRelation P1-T1 true", hasRelation(&m, idP(1), idT(1)));
    cek("pasangan sama ditolak", !addRelation(&m, idP(1), idT(1)));
    cek("setelah duplikat: tidak berubah", utuh(&m, 3, 3, 1));
    cek("halaman belum terdaftar ditolak", !addRelation(&m, idP(9), idT(1)));
    cek("tag belum terdaftar ditolak", !addRelation(&m, idP(1), idT(9)));
    cek("keduanya belum terdaftar ditolak", !addRelation(&m, idP(8), idT(9)));
    cek("setelah penolakan: tidak berubah", utuh(&m, 3, 3, 1));

    cek("satu halaman 3 tag: pasang P1-T3", addRelation(&m, idP(1), idT(3)));
    cek("rantai P1 terurut: T1, T3", rantaiPageSama(&m, 1, a13, 2));
    cek("pasang P1-T2 (disisipkan di tengah)", addRelation(&m, idP(1), idT(2)));
    cek("rantai P1 terurut: T1, T2, T3", rantaiPageSama(&m, 1, a123, 3));

    cek("satu tag 3 halaman: pasang P3-T1", addRelation(&m, idP(3), idT(1)));
    cek("rantai T1 terurut: P1, P3", rantaiTagSama(&m, 1, a13, 2));
    cek("pasang P2-T1 (disisipkan di tengah)", addRelation(&m, idP(2), idT(1)));
    cek("rantai T1 terurut: P1, P2, P3", rantaiTagSama(&m, 1, a123, 3));

    cek("rantai P2 hanya T1", rantaiPageSama(&m, 2, a1, 1));
    cek("rantai P3 hanya T1", rantaiPageSama(&m, 3, a1, 1));
    cek("rantai T2 hanya P1", rantaiTagSama(&m, 2, a1, 1));
    cek("rantai T3 hanya P1", rantaiTagSama(&m, 3, a1, 1));
    cek("utuh: 3 halaman, 3 tag, 5 relasi", utuh(&m, 3, 3, 5));

    clearMultilist(&m);
}

void test_lepas(void) {
    Multilist m;
    int a12[] = {1, 2};
    int a13[] = {1, 3};
    int a23[] = {2, 3};
    int a123[] = {1, 2, 3};

    printf("== Multilist: lepas relasi ==\n");
    createMultilist(&m);
    setup(siapkanGrid(&m, 3));
    cek("grid 3x3: 9 relasi, semua rantai berisi 1, 2, 3",
        utuh(&m, 3, 3, 9)
        && semuaRantaiPageSama(&m, 3, a123, 3)
        && semuaRantaiTagSama(&m, 3, a123, 3));

    cek("lepas P1-T2 (tengah rantai P1, awal rantai T2)", deleteRelation(&m, idP(1), idT(2)));
    cek("rantai P1 jadi T1, T3", rantaiPageSama(&m, 1, a13, 2));
    cek("rantai T2 jadi P2, P3", rantaiTagSama(&m, 2, a23, 2));
    cek("relasi lain tidak ikut terlepas",
        rantaiPageSama(&m, 2, a123, 3) && rantaiPageSama(&m, 3, a123, 3)
        && rantaiTagSama(&m, 1, a123, 3) && rantaiTagSama(&m, 3, a123, 3));
    cek("hasRelation P1-T2 false", !hasRelation(&m, idP(1), idT(2)));
    cek("utuh: 8 relasi", utuh(&m, 3, 3, 8));

    cek("lepas P2-T1 (awal rantai P2, tengah rantai T1)", deleteRelation(&m, idP(2), idT(1)));
    cek("rantai P2 jadi T2, T3", rantaiPageSama(&m, 2, a23, 2));
    cek("rantai T1 jadi P1, P3", rantaiTagSama(&m, 1, a13, 2));
    cek("utuh: 7 relasi", utuh(&m, 3, 3, 7));

    cek("lepas P3-T3 (akhir rantai P3, akhir rantai T3)", deleteRelation(&m, idP(3), idT(3)));
    cek("rantai P3 jadi T1, T2", rantaiPageSama(&m, 3, a12, 2));
    cek("rantai T3 jadi P1, P2", rantaiTagSama(&m, 3, a12, 2));
    cek("utuh: 6 relasi", utuh(&m, 3, 3, 6));

    cek("semua rantai halaman sesuai",
        rantaiPageSama(&m, 1, a13, 2) && rantaiPageSama(&m, 2, a23, 2)
        && rantaiPageSama(&m, 3, a12, 2));
    cek("semua rantai tag sesuai",
        rantaiTagSama(&m, 1, a13, 2) && rantaiTagSama(&m, 2, a23, 2)
        && rantaiTagSama(&m, 3, a12, 2));

    cek("lepas relasi yang sudah tidak ada ditolak", !deleteRelation(&m, idP(1), idT(2)));
    cek("lepas dengan halaman belum terdaftar ditolak", !deleteRelation(&m, idP(9), idT(1)));
    cek("lepas dengan tag belum terdaftar ditolak", !deleteRelation(&m, idP(1), idT(9)));
    cek("setelah semua penolakan: tidak berubah", utuh(&m, 3, 3, 6));

    cek("lepas sisa relasi satu per satu",
        deleteRelation(&m, idP(1), idT(1)) && deleteRelation(&m, idP(1), idT(3))
        && deleteRelation(&m, idP(2), idT(2)) && deleteRelation(&m, idP(2), idT(3))
        && deleteRelation(&m, idP(3), idT(1)) && deleteRelation(&m, idP(3), idT(2)));
    cek("semua relasi lepas, header tetap ada", utuh(&m, 3, 3, 0));
    cek("semua rantai kosong",
        semuaRantaiPageSama(&m, 3, NULL, 0) && semuaRantaiTagSama(&m, 3, NULL, 0));

    clearMultilist(&m);
}

void test_sample(void) {
    Multilist m;
    int pt1[] = {1, 3};
    int pt2[] = {2};
    int tp1[] = {1};
    int tp2[] = {2};
    int tp3[] = {1};

    printf("== Multilist: data sample F07 ==\n");
    createMultilist(&m);
    setup(siapkanSample(&m));

    cek("rantai T1 berisi P1 dan P3", rantaiTagSama(&m, 1, pt1, 2));
    cek("rantai T2 berisi P2", rantaiTagSama(&m, 2, pt2, 1));
    cek("rantai P1 berisi T1", rantaiPageSama(&m, 1, tp1, 1));
    cek("rantai P2 berisi T2", rantaiPageSama(&m, 2, tp2, 1));
    cek("rantai P3 berisi T1", rantaiPageSama(&m, 3, tp3, 1));
    cek("countTagPages T1 = 2", countTagPages(&m, idT(1)) == 2);
    cek("countTagPages T2 = 1", countTagPages(&m, idT(2)) == 1);
    cek("countTagPages tag belum terdaftar = 0", countTagPages(&m, idT(9)) == 0);
    cek("hasRelation P3-T1 true", hasRelation(&m, idP(3), idT(1)));
    cek("hasRelation P3-T2 false", !hasRelation(&m, idP(3), idT(2)));
    cek("utuh: 3 halaman, 2 tag, 3 relasi", utuh(&m, 3, 2, 3));

    clearMultilist(&m);
}

void test_selektor(void) {
    Multilist m;
    const MultilistPage *ph;
    const MultilistTag *th;
    const MultilistRelation *r;

    printf("== Multilist: selektor penelusuran ==\n");
    createMultilist(&m);
    setup(siapkanSample(&m));

    ph = getFirstPageHeader(&m);
    cek("header halaman pertama: P1", ph != NULL && isEqualID(getPageHeaderId(ph), idP(1)));
    ph = getNextPageHeader(ph);
    cek("header halaman berikutnya: P2", ph != NULL && isEqualID(getPageHeaderId(ph), idP(2)));
    ph = getNextPageHeader(ph);
    cek("header halaman berikutnya: P3", ph != NULL && isEqualID(getPageHeaderId(ph), idP(3)));
    ph = getNextPageHeader(ph);
    cek("setelah P3: NULL", ph == NULL);

    th = getFirstTagHeader(&m);
    cek("header tag pertama: T1", th != NULL && isEqualID(getTagHeaderId(th), idT(1)));
    th = getNextTagHeader(th);
    cek("header tag berikutnya: T2", th != NULL && isEqualID(getTagHeaderId(th), idT(2)));
    th = getNextTagHeader(th);
    cek("setelah T2: NULL", th == NULL);

    r = getFirstRelationOfPage(findPageHeader(&m, idP(1)));
    cek("relasi pertama P1: P1-T1",
        r != NULL && isEqualID(getRelationPageId(r), idP(1))
        && isEqualID(getRelationTagId(r), idT(1)));
    cek("relasi berikutnya di rantai halaman P1: NULL", getNextRelationInPage(r) == NULL);

    r = getFirstRelationOfTag(findTagHeader(&m, idT(1)));
    cek("relasi pertama T1: P1-T1",
        r != NULL && isEqualID(getRelationPageId(r), idP(1))
        && isEqualID(getRelationTagId(r), idT(1)));
    r = getNextRelationInTag(r);
    cek("relasi berikutnya di rantai tag T1: P3-T1",
        r != NULL && isEqualID(getRelationPageId(r), idP(3))
        && isEqualID(getRelationTagId(r), idT(1)));
    cek("setelah itu: NULL", getNextRelationInTag(r) == NULL);

    cek("P1-T1 adalah node yang sama di kedua rantai",
        getFirstRelationOfPage(findPageHeader(&m, idP(1)))
        == getFirstRelationOfTag(findTagHeader(&m, idT(1))));
    cek("header dengan relasi: relasi pertama bukan NULL",
        getFirstRelationOfPage(findPageHeader(&m, idP(2))) != NULL
        && getFirstRelationOfTag(findTagHeader(&m, idT(2))) != NULL);

    setup(addPageHeader(&m, idP(4)) && addTagHeader(&m, idT(3)));
    cek("header halaman tanpa relasi: relasi pertama NULL",
        getFirstRelationOfPage(findPageHeader(&m, idP(4))) == NULL);
    cek("header tag tanpa relasi: relasi pertama NULL",
        getFirstRelationOfTag(findTagHeader(&m, idT(3))) == NULL);
    cek("utuh: 4 halaman, 3 tag, 3 relasi", utuh(&m, 4, 3, 3));

    clearMultilist(&m);
}

void test_kasus3_f07(void) {
    Multilist m;
    int p2[] = {2};

    printf("== Multilist: KASUS 3 F07 (hapus tag T1) ==\n");
    createMultilist(&m);
    setup(siapkanSample(&m));

    cek("hapus header T1 berhasil", deleteTagHeader(&m, idT(1)));
    cek("T1 tidak ada lagi", findTagHeader(&m, idT(1)) == NULL);
    cek("countTagPages T2 tetap 1", countTagPages(&m, idT(2)) == 1);
    cek("rantai P1 kosong", rantaiPageSama(&m, 1, NULL, 0));
    cek("rantai P3 kosong", rantaiPageSama(&m, 3, NULL, 0));
    cek("header P1 dan P3 tetap ada",
        findPageHeader(&m, idP(1)) != NULL && findPageHeader(&m, idP(3)) != NULL);
    cek("rantai P2 tetap berisi T2", rantaiPageSama(&m, 2, p2, 1));
    cek("countTagPages T1 setelah dihapus = 0", countTagPages(&m, idT(1)) == 0);
    cek("utuh: 3 halaman, 1 tag, 1 relasi", utuh(&m, 3, 1, 1));

    clearMultilist(&m);
}

void test_pagedelete(void) {
    Multilist m;
    int t1[] = {1};

    printf("== Multilist: PAGEDELETE (hapus halaman) ==\n");
    createMultilist(&m);
    setup(siapkanSample(&m));

    cek("hapus header P3 berhasil", deletePageHeader(&m, idP(3)));
    cek("P3 tidak ada lagi", findPageHeader(&m, idP(3)) == NULL);
    cek("countTagPages T1 menjadi 1", countTagPages(&m, idT(1)) == 1);
    cek("rantai T1 hanya P1", rantaiTagSama(&m, 1, t1, 1));
    cek("T1 dan T2 tetap ada",
        findTagHeader(&m, idT(1)) != NULL && findTagHeader(&m, idT(2)) != NULL);
    cek("utuh: 2 halaman, 2 tag, 2 relasi", utuh(&m, 2, 2, 2));

    cek("hapus header P1 berhasil", deletePageHeader(&m, idP(1)));
    cek("countTagPages T1 menjadi 0", countTagPages(&m, idT(1)) == 0);
    cek("header T1 tetap ada dengan 0 halaman",
        findTagHeader(&m, idT(1)) != NULL
        && getFirstRelationOfTag(findTagHeader(&m, idT(1))) == NULL);
    cek("utuh: 1 halaman, 2 tag, 1 relasi", utuh(&m, 1, 2, 1));

    clearMultilist(&m);
}

void test_hapus_header_halaman(void) {
    Multilist m;
    int h134[] = {1, 3, 4};
    int h34[] = {3, 4};
    int h3[] = {3};

    printf("== Multilist: hapus header halaman (tengah, awal, akhir, satu-satunya) ==\n");
    createMultilist(&m);
    setup(siapkanGrid(&m, 4));
    cek("grid 4x4: 16 relasi", utuh(&m, 4, 4, 16));

    cek("hapus P2 (tengah daftar) berhasil", deletePageHeader(&m, idP(2)));
    cek("header halaman: P1, P3, P4", headerPageSama(&m, h134, 3));
    cek("utuh: 3 halaman, 4 tag, 12 relasi", utuh(&m, 3, 4, 12));

    cek("hapus P1 (awal daftar) berhasil", deletePageHeader(&m, idP(1)));
    cek("header halaman: P3, P4", headerPageSama(&m, h34, 2));
    cek("utuh: 2 halaman, 4 tag, 8 relasi", utuh(&m, 2, 4, 8));

    cek("hapus P4 (akhir daftar) berhasil", deletePageHeader(&m, idP(4)));
    cek("header halaman: P3", headerPageSama(&m, h3, 1));
    cek("utuh: 1 halaman, 4 tag, 4 relasi", utuh(&m, 1, 4, 4));

    cek("hapus P3 (satu-satunya) berhasil", deletePageHeader(&m, idP(3)));
    cek("header halaman kosong", headerPageSama(&m, NULL, 0));
    cek("utuh: 0 halaman, 4 tag, 0 relasi", utuh(&m, 0, 4, 0));

    cek("hapus halaman belum terdaftar ditolak", !deletePageHeader(&m, idP(9)));
    cek("hapus halaman yang sudah dihapus ditolak", !deletePageHeader(&m, idP(3)));
    cek("setelah penolakan: tidak berubah", utuh(&m, 0, 4, 0));

    clearMultilist(&m);
}

void test_hapus_header_tag(void) {
    Multilist m;
    int h134[] = {1, 3, 4};
    int h34[] = {3, 4};
    int h3[] = {3};

    printf("== Multilist: hapus header tag (tengah, awal, akhir, satu-satunya) ==\n");
    createMultilist(&m);
    setup(siapkanGrid(&m, 4));
    cek("grid 4x4: 16 relasi", utuh(&m, 4, 4, 16));

    cek("hapus T2 (tengah daftar) berhasil", deleteTagHeader(&m, idT(2)));
    cek("header tag: T1, T3, T4", headerTagSama(&m, h134, 3));
    cek("utuh: 4 halaman, 3 tag, 12 relasi", utuh(&m, 4, 3, 12));

    cek("hapus T1 (awal daftar) berhasil", deleteTagHeader(&m, idT(1)));
    cek("header tag: T3, T4", headerTagSama(&m, h34, 2));
    cek("utuh: 4 halaman, 2 tag, 8 relasi", utuh(&m, 4, 2, 8));

    cek("hapus T4 (akhir daftar) berhasil", deleteTagHeader(&m, idT(4)));
    cek("header tag: T3", headerTagSama(&m, h3, 1));
    cek("utuh: 4 halaman, 1 tag, 4 relasi", utuh(&m, 4, 1, 4));

    cek("hapus T3 (satu-satunya) berhasil", deleteTagHeader(&m, idT(3)));
    cek("header tag kosong", headerTagSama(&m, NULL, 0));
    cek("utuh: 4 halaman, 0 tag, 0 relasi", utuh(&m, 4, 0, 0));

    cek("hapus tag belum terdaftar ditolak", !deleteTagHeader(&m, idT(9)));
    cek("hapus tag yang sudah dihapus ditolak", !deleteTagHeader(&m, idT(3)));
    cek("setelah penolakan: tidak berubah", utuh(&m, 4, 0, 0));

    clearMultilist(&m);
}

void test_daftar_ulang(void) {
    Multilist m;

    printf("== Multilist: daftar ulang ID yang sudah dihapus ==\n");
    createMultilist(&m);
    setup(siapkanSample(&m));

    cek("hapus P3", deletePageHeader(&m, idP(3)));
    cek("daftar ulang P3 berhasil", addPageHeader(&m, idP(3)));
    cek("P3 baru tidak punya relasi",
        getFirstRelationOfPage(findPageHeader(&m, idP(3))) == NULL);
    cek("hasRelation P3-T1 false", !hasRelation(&m, idP(3), idT(1)));
    cek("countTagPages T1 tetap 1 (hanya P1)", countTagPages(&m, idT(1)) == 1);
    cek("utuh: 3 halaman, 2 tag, 2 relasi", utuh(&m, 3, 2, 2));

    cek("hapus T1", deleteTagHeader(&m, idT(1)));
    cek("daftar ulang T1 berhasil", addTagHeader(&m, idT(1)));
    cek("T1 baru tidak punya relasi",
        getFirstRelationOfTag(findTagHeader(&m, idT(1))) == NULL);
    cek("countTagPages T1 = 0", countTagPages(&m, idT(1)) == 0);
    cek("hasRelation P1-T1 false", !hasRelation(&m, idP(1), idT(1)));
    cek("rantai P1 kosong", rantaiPageSama(&m, 1, NULL, 0));
    cek("utuh: 3 halaman, 2 tag, 1 relasi", utuh(&m, 3, 2, 1));

    clearMultilist(&m);
}

void test_satu_header(void) {
    Multilist m;

    printf("== Multilist: pasang saat hanya satu header terdaftar ==\n");
    createMultilist(&m);
    setup(addPageHeader(&m, idP(1)));
    cek("hanya halaman terdaftar: pasang ditolak", !addRelation(&m, idP(1), idT(1)));
    cek("tidak berubah", utuh(&m, 1, 0, 0));
    clearMultilist(&m);

    createMultilist(&m);
    setup(addTagHeader(&m, idT(1)));
    cek("hanya tag terdaftar: pasang ditolak", !addRelation(&m, idP(1), idT(1)));
    cek("tidak berubah", utuh(&m, 0, 1, 0));
    clearMultilist(&m);
}

void test_prefix_tertukar(void) {
    Multilist m;

    printf("== Multilist: argumen dengan prefix salah atau tertukar ==\n");
    createMultilist(&m);
    setup(siapkanSample(&m));

    /* Angka ID di sini sengaja yang akan berhasil kalau prefix tidak dicek:
       7 belum terdaftar, dan pasangan P1-T2 serta P2-T1 belum ada */
    cek("addPageHeader dengan ID tag ditolak", !addPageHeader(&m, idT(7)));
    cek("addPageHeader berprefix B ditolak", !addPageHeader(&m, createID('B', 7)));
    cek("addTagHeader dengan ID halaman ditolak", !addTagHeader(&m, idP(7)));
    cek("findPageHeader dengan ID tag NULL", findPageHeader(&m, idT(1)) == NULL);
    cek("findTagHeader dengan ID halaman NULL", findTagHeader(&m, idP(1)) == NULL);
    cek("hasRelation tertukar false", !hasRelation(&m, idT(1), idP(1)));
    cek("addRelation tertukar ditolak", !addRelation(&m, idT(2), idP(1)));
    cek("addRelation dua ID tag ditolak", !addRelation(&m, idT(1), idT(2)));
    cek("addRelation dua ID halaman ditolak", !addRelation(&m, idP(1), idP(2)));
    cek("deleteRelation tertukar ditolak", !deleteRelation(&m, idT(1), idP(1)));
    cek("deleteRelation dua ID halaman ditolak", !deleteRelation(&m, idP(1), idP(1)));
    cek("deletePageHeader dengan ID tag ditolak", !deletePageHeader(&m, idT(1)));
    cek("deleteTagHeader dengan ID halaman ditolak", !deleteTagHeader(&m, idP(1)));
    cek("countTagPages dengan ID halaman = 0", countTagPages(&m, idP(1)) == 0);
    cek("setelah semua penolakan: tidak berubah", utuh(&m, 3, 2, 3));
    cek("countTagPages T1 tetap 2", countTagPages(&m, idT(1)) == 2);

    clearMultilist(&m);
}

void test_bersihkan(void) {
    Multilist m;

    printf("== Multilist: bersihkan semua ==\n");
    createMultilist(&m);
    clearMultilist(&m);
    cek("clear pada Multilist yang baru dibuat: tetap kosong", isMultilistEmpty(&m));

    setup(siapkanSample(&m));
    clearMultilist(&m);
    cek("setelah clear: kosong", isMultilistEmpty(&m));
    cek("setelah clear: tidak ada header",
        getFirstPageHeader(&m) == NULL && getFirstTagHeader(&m) == NULL);

    clearMultilist(&m);
    cek("clear kedua kali: tetap kosong", isMultilistEmpty(&m));
    cek("header lama tidak ditemukan",
        findPageHeader(&m, idP(1)) == NULL && findTagHeader(&m, idT(1)) == NULL);

    setup(siapkanSample(&m));
    cek("dipakai lagi: isi sama seperti sample",
        utuh(&m, 3, 2, 3) && countTagPages(&m, idT(1)) == 2);
    clearMultilist(&m);
}

int main(void) {
    test_header();
    test_pasang();
    test_lepas();
    test_sample();
    test_selektor();
    test_kasus3_f07();
    test_pagedelete();
    test_hapus_header_halaman();
    test_hapus_header_tag();
    test_daftar_ulang();
    test_satu_header();
    test_prefix_tertukar();
    test_bersihkan();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}