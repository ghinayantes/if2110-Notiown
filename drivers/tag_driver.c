#include "adt/header/sederhana/tag.h"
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

/* Tag berisi nilai penanda, untuk mengecek tidak ada yang berubah saat gagal */
void isiSentinel(Tag *t) {
    t->tagId = createID('T', 999);
    strcopy(t->name, "sentinel");
}

int sentinelUtuh(const Tag *t) {
    return isEqualID(t->tagId, createID('T', 999))
        && strequal(t->name, "sentinel");
}

void cek_nama_lolos(const char *nama) {
    if (isTagNameValid(nama)) {
        lulus++;
        printf("[PASS] nama lolos: \"%s\"\n", nama);
    } else {
        gagal++;
        printf("[FAIL] nama lolos: \"%s\"\n", nama);
    }
}

void cek_nama_tolak(const char *nama) {
    if (!isTagNameValid(nama)) {
        lulus++;
        printf("[PASS] nama ditolak: \"%s\"\n", nama);
    } else {
        gagal++;
        printf("[FAIL] nama ditolak: \"%s\"\n", nama);
    }
}

/* createTag harus menolak, dan Tag tidak boleh berubah */
void cek_buat_tolak(const char *nama, ID tagId, const char *name) {
    Tag t;
    int ok;
    isiSentinel(&t);
    ok = createTag(tagId, name, &t);
    cek(nama, !ok && sentinelUtuh(&t));
}

/* Membandingkan dua nama lewat Tag (kedua nama harus valid) */
int bandingNama(const char *n1, const char *n2) {
    Tag a, b;
    int ok = createTag(createID('T', 1), n1, &a)
          && createTag(createID('T', 2), n2, &b);
    cek("setup bandingNama: kedua nama valid", ok);
    if (!ok) {
        return 0;   /* hasilnya tidak bermakna, kegagalan sudah tercatat di atas */
    }
    return compareTagName(&a, &b);
}

void test_validasi_nama(void) {
    char buf[MAX_LEN + 2];

    printf("== Tag: validasi nama lolos ==\n");
    cek_nama_lolos("anomali");
    cek_nama_lolos("a");
    cek_nama_lolos("tag_2");
    cek_nama_lolos("ke-3");
    cek_nama_lolos("123");
    cek_nama_lolos("_");
    cek_nama_lolos("-");
    isi(buf, MAX_LEN, 'a');
    cek("panjang tepat MAX_LEN lolos", isTagNameValid(buf));

    printf("== Tag: validasi nama ditolak ==\n");
    cek_nama_tolak("");
    cek_nama_tolak("Anomali");
    cek_nama_tolak("ANOMALI");
    cek_nama_tolak("tag baru");
    cek_nama_tolak("tag\t");
    cek_nama_tolak("tag\n");
    cek_nama_tolak("tag;");
    cek_nama_tolak("tag,");
    cek_nama_tolak("\"tag\"");
    cek_nama_tolak("tag.");
    cek_nama_tolak("tag!");
    cek_nama_tolak("\xC3\xA9");     /* "é" dalam UTF-8 */
    cek_nama_tolak("\xE9");         /* "é" satu byte (Latin-1) */
    isi(buf, MAX_LEN + 1, 'a');
    cek("panjang MAX_LEN+1 ditolak", !isTagNameValid(buf));
}

void test_konstruktor(void) {
    char buf[MAX_LEN + 2];
    Tag t;
    ID t1 = createID('T', 1);

    printf("== Tag: konstruktor berhasil ==\n");
    strcopy(buf, "anomali");
    cek("createTag berhasil", createTag(t1, buf, &t));
    cek("selektor tagId benar", isEqualID(getTagId(&t), t1));
    cek("selektor nama benar", strequal(getTagName(&t), "anomali"));
    cek("nama disalin, bukan pointer ke buf", getTagName(&t) != buf);
    isi(buf, 3, 'x');
    cek("nama tetap utuh setelah buf diubah", strequal(getTagName(&t), "anomali"));

    isi(buf, MAX_LEN, 'a');
    cek("nama tepat MAX_LEN berhasil", createTag(t1, buf, &t) && strequal(getTagName(&t), buf));

    printf("== Tag: konstruktor gagal ==\n");
    cek_buat_tolak("tolak tagId prefix P", createID('P', 1), "anomali");
    cek_buat_tolak("tolak tagId prefix B", createID('B', 1), "anomali");
    cek_buat_tolak("tolak tagId T0", createID('T', 0), "anomali");
    cek_buat_tolak("tolak tagId T-1", createID('T', -1), "anomali");
    cek_buat_tolak("tolak nama kosong", t1, "");
    cek_buat_tolak("tolak nama huruf besar", t1, "Anomali");
    cek_buat_tolak("tolak nama berisi spasi", t1, "tag baru");
    isi(buf, MAX_LEN + 1, 'a');
    cek_buat_tolak("tolak nama MAX_LEN+1", t1, buf);
}

void test_pembanding(void) {
    printf("== Tag: pembanding nama ==\n");
    cek("anomali < rencana", bandingNama("anomali", "rencana") < 0);
    cek("rencana > anomali", bandingNama("rencana", "anomali") > 0);
    cek("nama sama -> 0", bandingNama("anomali", "anomali") == 0);
    cek("a < ab (prefix lebih pendek duluan)", bandingNama("a", "ab") < 0);
    cek("a-b < a_b", bandingNama("a-b", "a_b") < 0);
    cek("a1 < a_b", bandingNama("a1", "a_b") < 0);
    cek("tag10 < tag9 (urutan string, bukan angka)", bandingNama("tag10", "tag9") < 0);
}

int main(void) {
    test_validasi_nama();
    test_konstruktor();
    test_pembanding();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}