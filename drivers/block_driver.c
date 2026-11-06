#include "adt/header/sederhana/block.h"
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

/* Block berisi nilai penanda, untuk mengecek tidak ada yang berubah saat gagal */
void isiSentinel(Block *b) {
    b->blockId = createID('B', 999);
    b->pageId = createID('P', 999);
    b->type = BLOCK_CHECK;
    strcopy(b->text, "sentinel");
    b->checked = true;
}

int sentinelUtuh(const Block *b) {
    return isEqualID(b->blockId, createID('B', 999))
        && isEqualID(b->pageId, createID('P', 999))
        && b->type == BLOCK_CHECK
        && strequal(b->text, "sentinel")
        && b->checked;
}

/* createBlock harus berhasil, semua selektor sesuai, dan checked == false */
void cek_buat_valid(const char *nama, ID blockId, ID pageId, BlockType type, const char *text) {
    Block b;
    int ok = createBlock(blockId, pageId, type, text, &b);
    cek(nama, ok
        && isEqualID(getBlockId(&b), blockId)
        && isEqualID(getBlockPageId(&b), pageId)
        && getBlockType(&b) == type
        && isCheckBlock(&b) == (type == BLOCK_CHECK)
        && strequal(getBlockText(&b), text)
        && !isBlockChecked(&b));
}

/* createBlock harus menolak, dan Block tidak boleh berubah */
void cek_buat_tolak(const char *nama, ID blockId, ID pageId, BlockType type, const char *text) {
    Block b;
    int ok;
    isiSentinel(&b);
    ok = createBlock(blockId, pageId, type, text, &b);
    cek(nama, !ok && sentinelUtuh(&b));
}

void test_validasi_teks(void) {
    char buf[MAX_LEN + 2];

    printf("== Block: validasi teks ==\n");
    cek("teks normal lolos", isBlockTextValid("Catatan rapat"));
    cek("kosong ditolak", !isBlockTextValid(""));
    cek("spasi saja ditolak", !isBlockTextValid("   "));
    cek("tab saja ditolak", !isBlockTextValid("\t"));
    cek("spasi dan tab ditolak", !isBlockTextValid(" \t "));
    cek("berisi newline ditolak", !isBlockTextValid("baris1\nbaris2"));
    cek("newline saja ditolak", !isBlockTextValid("\n"));
    isi(buf, MAX_LEN, 'a');
    cek("panjang tepat MAX_LEN lolos", isBlockTextValid(buf));
    isi(buf, MAX_LEN + 1, 'a');
    cek("panjang MAX_LEN+1 ditolak", !isBlockTextValid(buf));
    cek("berisi tanda petik dan koma lolos", isBlockTextValid("Halo, \"dunia\""));
}

void test_konstruktor(void) {
    ID b1 = createID('B', 1);
    ID p1 = createID('P', 1);
    char buf[MAX_LEN + 2];

    printf("== Block: konstruktor ==\n");
    cek_buat_valid("TEXT berhasil", b1, p1, BLOCK_TEXT, "Isi blok teks");
    cek_buat_valid("CHECK berhasil", b1, p1, BLOCK_CHECK, "Beli kopi");

    cek_buat_tolak("tolak type di luar enum", b1, p1, (BlockType)99, "Teks");
    cek_buat_tolak("tolak blockId B0", createID('B', 0), p1, BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak blockId B-1", createID('B', -1), p1, BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak blockId prefix P", createID('P', 1), p1, BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak blockId prefix T", createID('T', 1), p1, BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak pageId prefix B", b1, createID('B', 1), BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak pageId prefix T", b1, createID('T', 1), BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak pageId P0", b1, createID('P', 0), BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak pageId P-1", b1, createID('P', -1), BLOCK_TEXT, "Teks");
    cek_buat_tolak("tolak teks kosong", b1, p1, BLOCK_TEXT, "");
    cek_buat_tolak("tolak teks spasi saja", b1, p1, BLOCK_CHECK, "   ");
    cek_buat_tolak("tolak teks berisi newline", b1, p1, BLOCK_TEXT, "a\nb");
    isi(buf, MAX_LEN + 1, 'a');
    cek_buat_tolak("tolak teks MAX_LEN+1", b1, p1, BLOCK_TEXT, buf);
}

void test_ganti_teks(void) {
    ID b1 = createID('B', 1);
    ID p1 = createID('P', 1);
    char buf[MAX_LEN + 2];
    Block c, t;

    printf("== Block: ganti teks ==\n");
    createBlock(b1, p1, BLOCK_CHECK, "Teks lama", &c);
    setBlockChecked(&c, true);

    cek("CHECK: ganti teks berhasil", setBlockText(&c, "Teks baru"));
    cek("CHECK: teks berubah", strequal(getBlockText(&c), "Teks baru"));
    cek("CHECK: tipe tetap CHECK", getBlockType(&c) == BLOCK_CHECK);
    cek("CHECK: status tetap DONE", isBlockChecked(&c));
    cek("CHECK: ID tidak berubah",
        isEqualID(getBlockId(&c), b1) && isEqualID(getBlockPageId(&c), p1));

    createBlock(b1, p1, BLOCK_TEXT, "Teks lama", &t);
    cek("TEXT: ganti teks berhasil", setBlockText(&t, "Teks baru"));
    cek("TEXT: tipe tetap TEXT dan checked false",
        getBlockType(&t) == BLOCK_TEXT && !isBlockChecked(&t));

    cek("ganti ke teks kosong ditolak", !setBlockText(&c, ""));
    cek("ganti ke spasi saja ditolak", !setBlockText(&c, "   "));
    cek("ganti ke tab saja ditolak", !setBlockText(&c, "\t"));
    cek("ganti ke teks berisi newline ditolak", !setBlockText(&c, "a\nb"));
    isi(buf, MAX_LEN + 1, 'a');
    cek("ganti ke teks MAX_LEN+1 ditolak", !setBlockText(&c, buf));
    cek("teks lama tetap setelah gagal", strequal(getBlockText(&c), "Teks baru"));
    cek("tipe dan status tetap setelah gagal", getBlockType(&c) == BLOCK_CHECK && isBlockChecked(&c));
    isi(buf, MAX_LEN, 'a');
    cek("ganti ke teks tepat MAX_LEN berhasil", setBlockText(&c, buf));
    cek("teks tepat MAX_LEN tersalin utuh", strequal(getBlockText(&c), buf));
    cek("tipe dan status tetap setelah MAX_LEN", getBlockType(&c) == BLOCK_CHECK && isBlockChecked(&c));
}

void test_ubah_status(void) {
    ID b1 = createID('B', 1);
    ID p1 = createID('P', 1);
    Block c, t;

    printf("== Block: ubah status ==\n");
    createBlock(b1, p1, BLOCK_CHECK, "Tugas", &c);
    cek("CHECK baru: status TODO", !isBlockChecked(&c));
    cek("TODO ke TODO berhasil", setBlockChecked(&c, false) && !isBlockChecked(&c));
    cek("TODO ke DONE berhasil", setBlockChecked(&c, true) && isBlockChecked(&c));
    cek("DONE ke DONE berhasil", setBlockChecked(&c, true) && isBlockChecked(&c));
    cek("DONE ke TODO berhasil", setBlockChecked(&c, false) && !isBlockChecked(&c));
    cek("teks tidak berubah", strequal(getBlockText(&c), "Tugas"));

    createBlock(b1, p1, BLOCK_TEXT, "Catatan", &t);
    cek("TEXT: ubah ke DONE ditolak", !setBlockChecked(&t, true));
    cek("TEXT: checked tetap false", !isBlockChecked(&t));
    cek("TEXT: ubah ke TODO ditolak", !setBlockChecked(&t, false));
    cek("TEXT: checked tetap false setelah itu", !isBlockChecked(&t));
}

/* parseBlockType harus berhasil dengan nilai harap */
void cek_tipe_valid(const char *input, BlockType harap) {
    BlockType t = (harap == BLOCK_TEXT) ? BLOCK_CHECK : BLOCK_TEXT;
    int ok = parseBlockType(input, &t);
    if (ok && t == harap) {
        lulus++;
        printf("[PASS] parseBlockType \"%s\" lolos\n", input);
    } else {
        gagal++;
        printf("[FAIL] parseBlockType \"%s\" (ok=%d)\n", input, ok);
    }
}

/* parseBlockType harus menolak, hasil tidak berubah */
void cek_tipe_tolak(const char *input) {
    BlockType t = BLOCK_CHECK;
    int ok = parseBlockType(input, &t);
    if (!ok && t == BLOCK_CHECK) {
        lulus++;
        printf("[PASS] parseBlockType \"%s\" ditolak\n", input);
    } else {
        gagal++;
        printf("[FAIL] parseBlockType \"%s\" (ok=%d)\n", input, ok);
    }
}

/* parseBlockStatus harus berhasil dengan nilai harap (0 = TODO, 1 = DONE) */
void cek_status_valid(const char *input, int harap) {
    boolean s = harap ? false : true;
    int ok = parseBlockStatus(input, &s);
    if (ok && (s ? 1 : 0) == harap) {
        lulus++;
        printf("[PASS] parseBlockStatus \"%s\" lolos\n", input);
    } else {
        gagal++;
        printf("[FAIL] parseBlockStatus \"%s\" (ok=%d)\n", input, ok);
    }
}

/* parseBlockStatus harus menolak, hasil tidak berubah */
void cek_status_tolak(const char *input) {
    boolean s = true;
    int ok = parseBlockStatus(input, &s);
    if (!ok && s) {
        lulus++;
        printf("[PASS] parseBlockStatus \"%s\" ditolak\n", input);
    } else {
        gagal++;
        printf("[FAIL] parseBlockStatus \"%s\" (ok=%d)\n", input, ok);
    }
}

void test_parsing(void) {
    printf("== Block: parsing tipe ==\n");
    cek_tipe_valid("TEXT", BLOCK_TEXT);
    cek_tipe_valid("CHECK", BLOCK_CHECK);
    cek_tipe_tolak("text");
    cek_tipe_tolak("");
    cek_tipe_tolak("CHECKS");
    cek_tipe_tolak("DONE ");
    cek_tipe_tolak("TODO");

    printf("== Block: parsing status ==\n");
    cek_status_valid("TODO", 0);
    cek_status_valid("DONE", 1);
    cek_status_tolak("todo");
    cek_status_tolak("");
    cek_status_tolak("DONES");
    cek_status_tolak("DONE ");
    cek_status_tolak("TEXT");
}

int main(void) {
    test_validasi_teks();
    test_konstruktor();
    test_ganti_teks();
    test_ubah_status();
    test_parsing();

    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}