#include "fitur/header/blockfitur.h"

#include <stdio.h>

static int lulus = 0;
static int gagal = 0;

static void cek(const char *nama, int kondisi) {
    if (kondisi) {
        lulus++;
        printf("[PASS] %s\n", nama);
    } else {
        gagal++;
        printf("[FAIL] %s\n", nama);
    }
}

/* Menyiapkan dua halaman tanpa blok, seperti jurnal baru setelah PAGEADD. */
static boolean setupWorkspace(Workspace *workspace) {
    Page page;
    int i;

    if (!workspaceInit(workspace)) {
        cek("inisialisasi workspace", false);
        workspaceDestroy(workspace);
        return false;
    }
    for (i = 1; i <= 2; i++) {
        if (!createPage(createID('P', i), createID('P', 0), "Halaman", &page) ||
            !workspaceAddPage(workspace, page)) {
            cek("menyiapkan halaman", false);
            workspaceDestroy(workspace);
            return false;
        }
    }
    createCounter(1, 3, 1, 1, &workspace->counter);
    return true;
}

/* Mengecek jumlah dan urutan ID blok pada satu halaman. */
static boolean urutanSesuai(const Workspace *workspace, int pageId, int harap[], int n) {
    const LinkedList *list = findBlocksByPage(workspace, createID('P', pageId));
    const LinkedListNode *node;
    int i;

    if (list == NULL) return false;
    node = list->first;
    for (i = 0; i < n; i++) {
        if (node == NULL || getBlockId(node->block).angka != harap[i]) return false;
        node = node->next;
    }
    return node == NULL;
}

/* Mengecek ID global, checklist TODO, dan penyisipan awal/tengah/akhir. */
static void testAddBlock(void) {
    Workspace workspace;
    ID id;
    Block *block;
    int harap[] = {3, 4, 1, 5};
    int halamanDua[] = {2};

    printf("== BLOCKADD ==\n");
    if (!setupWorkspace(&workspace)) return;
    cek("TEXT pertama mendapat B1", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "Portal ditemukan.", &id) == BLOCK_OK && id.angka == 1);
    cek("CHECK di halaman lain mendapat B2", addBlock(&workspace, createID('P', 2),
        BLOCK_CHECK, 1, "Bawa senter", &id) == BLOCK_OK && id.angka == 2);
    block = findBlockById(&workspace, createID('B', 2));
    cek("CHECK baru berstatus TODO", block != NULL && isCheckBlock(block)
        && !isBlockChecked(block) && getBlockPageId(block).angka == 2);
    cek("sisip di awal", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "Awal", &id) == BLOCK_OK);
    cek("sisip di tengah", addBlock(&workspace, createID('P', 1),
        BLOCK_CHECK, 2, "Tengah", &id) == BLOCK_OK);
    cek("sisip di akhir", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 4, "Akhir", &id) == BLOCK_OK);
    cek("urutan P1: B3, B4, B1, B5", urutanSesuai(&workspace, 1, harap, 4));
    cek("P2 tidak berubah", urutanSesuai(&workspace, 2, halamanDua, 1));
    cek("counter global berikutnya B6", getNextBlock(&workspace.counter) == 6);
    cek("workspace menjadi dirty", workspace.dirty);
    cek("lookup ID invalid tidak menemukan blok", findBlockById(&workspace,
        createID('P', 1)) == NULL && findBlockById(&workspace, createID('B', 0)) == NULL);
    workspaceDestroy(&workspace);
}

/* Mengecek input invalid tidak mengubah data, counter, dirty, atau ID output. */
static void testAddBlockTolak(void) {
    Workspace workspace;
    ID id = createID('B', 77);
    char panjang[MAX_LEN + 2];
    int i;

    printf("== BLOCKADD: input invalid ==\n");
    if (!setupWorkspace(&workspace)) return;
    for (i = 0; i <= MAX_LEN; i++) panjang[i] = 'a';
    panjang[MAX_LEN + 1] = '\0';
    cek("P0 ditolak", addBlock(&workspace, createID('P', 0),
        BLOCK_TEXT, 1, "Teks", &id) == BLOCK_PAGE_NOT_FOUND);
    cek("halaman tidak tersedia ditolak", addBlock(&workspace, createID('P', 99),
        BLOCK_TEXT, 1, "Teks", &id) == BLOCK_PAGE_NOT_FOUND);
    cek("prefix halaman salah ditolak", addBlock(&workspace, createID('B', 1),
        BLOCK_TEXT, 1, "Teks", &id) == BLOCK_PAGE_NOT_FOUND);
    cek("posisi 0 ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 0, "Teks", &id) == BLOCK_POSITION_INVALID);
    cek("posisi negatif ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, -1, "Teks", &id) == BLOCK_POSITION_INVALID);
    cek("posisi n+2 ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 2, "Teks", &id) == BLOCK_POSITION_INVALID);
    cek("tipe invalid ditolak", addBlock(&workspace, createID('P', 1),
        (BlockType)99, 1, "Teks", &id) == BLOCK_TYPE_INVALID);
    cek("teks kosong ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "", &id) == BLOCK_TEXT_INVALID);
    cek("teks blank ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, " \t ", &id) == BLOCK_TEXT_INVALID);
    cek("teks multiline ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "a\nb", &id) == BLOCK_TEXT_INVALID);
    cek("teks terlalu panjang ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, panjang, &id) == BLOCK_TEXT_INVALID);
    cek("kedua list dan storage tetap kosong", workspace.blockStorage == NULL
        && urutanSesuai(&workspace, 1, NULL, 0) && urutanSesuai(&workspace, 2, NULL, 0));
    cek("counter dan dirty tidak berubah", getNextBlock(&workspace.counter) == 1
        && !workspace.dirty);
    cek("ID output tidak berubah", isEqualID(id, createID('B', 77)));
    workspaceDestroy(&workspace);
}

/* Mengecek counter tidak overflow atau meninggalkan blok saat ID habis. */
static void testCounterBlock(void) {
    Workspace workspace;
    ID id = createID('B', 77);

    printf("== counter blok ==\n");
    if (!setupWorkspace(&workspace)) return;
    createCounter(1, 3, MAX_INT - 1, 1, &workspace.counter);
    cek("ID sebelum batas masih dapat dipakai", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "Batas ID", &id) == BLOCK_OK && id.angka == MAX_INT - 1);
    workspace.dirty = false;
    id = createID('B', 77);
    cek("counter penuh ditolak", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 2, "Tidak tersimpan", &id) == BLOCK_COUNTER_FULL);
    cek("counter tidak overflow", getNextBlock(&workspace.counter) == MAX_INT);
    cek("blok gagal tidak masuk storage", workspace.blockStorage != NULL
        && workspace.blockStorage->next == NULL && !workspace.dirty && id.angka == 77);
    workspaceDestroy(&workspace);
}

/* Mengecek edit hanya mengubah teks dan input gagal mempertahankan blok. */
static void testEditBlock(void) {
    Workspace workspace;
    ID id;
    Block *text;
    Block *check;
    char panjang[MAX_LEN + 2];
    int i;

    printf("== BLOCKEDIT ==\n");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan TEXT dan CHECK", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "Catatan awal", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 2), BLOCK_CHECK, 1, "Checklist", &id) == BLOCK_OK);
    text = findBlockById(&workspace, createID('B', 1));
    check = findBlockById(&workspace, createID('B', 2));
    if (text == NULL || check == NULL) {
        workspaceDestroy(&workspace);
        return;
    }
    checkBlock(&workspace, createID('B', 2), true);
    workspace.dirty = false;
    cek("edit TEXT berhasil", editBlock(&workspace, createID('B', 1),
        "Portal dekat gerbang timur.") == BLOCK_OK);
    cek("hanya teks TEXT berubah", strequal(getBlockText(text), "Portal dekat gerbang timur.")
        && getBlockId(text).angka == 1 && getBlockPageId(text).angka == 1
        && getBlockType(text) == BLOCK_TEXT && !isBlockChecked(text) && workspace.dirty);
    cek("edit CHECK berhasil", editBlock(&workspace, createID('B', 2),
        "Periksa koordinat") == BLOCK_OK);
    cek("tipe dan status CHECK tetap", isCheckBlock(check) && isBlockChecked(check)
        && getBlockPageId(check).angka == 2 && strequal(getBlockText(check), "Periksa koordinat"));
    workspace.dirty = false;
    cek("teks sama tetap berhasil tanpa dirty", editBlock(&workspace, createID('B', 1),
        "Portal dekat gerbang timur.") == BLOCK_OK && !workspace.dirty);
    cek("teks kosong ditolak", editBlock(&workspace, createID('B', 1), "") == BLOCK_TEXT_INVALID);
    cek("teks blank ditolak", editBlock(&workspace, createID('B', 1), " \t ") == BLOCK_TEXT_INVALID);
    cek("teks multiline ditolak", editBlock(&workspace, createID('B', 1), "a\nb") == BLOCK_TEXT_INVALID);
    for (i = 0; i <= MAX_LEN; i++) panjang[i] = 'a';
    panjang[MAX_LEN + 1] = '\0';
    cek("teks terlalu panjang ditolak", editBlock(&workspace, createID('B', 1),
        panjang) == BLOCK_TEXT_INVALID);
    cek("blok tidak tersedia ditolak", editBlock(&workspace, createID('B', 99),
        "Teks") == BLOCK_NOT_FOUND);
    cek("prefix ID salah ditolak", editBlock(&workspace, createID('P', 1),
        "Teks") == BLOCK_NOT_FOUND);
    cek("input gagal tidak mengubah data atau counter", !workspace.dirty
        && strequal(getBlockText(text), "Portal dekat gerbang timur.")
        && getNextBlock(&workspace.counter) == 3);
    workspaceDestroy(&workspace);
}

/* Mengecek status TODO/DONE dan penolakan CHECK terhadap blok TEXT. */
static void testCheckBlock(void) {
    Workspace workspace;
    ID id;
    Block *check;
    Block *text;

    printf("== CHECK ==\n");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan CHECK dan TEXT", addBlock(&workspace, createID('P', 1),
        BLOCK_CHECK, 1, "Bawa senter", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 2), BLOCK_TEXT, 1, "Catatan", &id) == BLOCK_OK);
    check = findBlockById(&workspace, createID('B', 1));
    text = findBlockById(&workspace, createID('B', 2));
    if (check == NULL || text == NULL) {
        workspaceDestroy(&workspace);
        return;
    }
    workspace.dirty = false;
    cek("TODO menjadi DONE", checkBlock(&workspace, createID('B', 1), true) == BLOCK_OK);
    cek("status berubah tanpa mengubah teks", isBlockChecked(check) && workspace.dirty
        && strequal(getBlockText(check), "Bawa senter"));
    workspace.dirty = false;
    cek("DONE ke DONE tidak menambah dirty",
        checkBlock(&workspace, createID('B', 1), true) == BLOCK_OK && !workspace.dirty);
    cek("DONE menjadi TODO", checkBlock(&workspace, createID('B', 1), false) == BLOCK_OK
        && !isBlockChecked(check));
    workspace.dirty = false;
    cek("TEXT tidak bisa menjadi checklist", checkBlock(&workspace, createID('B', 2),
        true) == BLOCK_NOT_CHECKLIST);
    cek("status boolean invalid ditolak", checkBlock(&workspace, createID('B', 1),
        2) == BLOCK_STATUS_INVALID);
    cek("blok tidak tersedia ditolak", checkBlock(&workspace, createID('B', 99),
        true) == BLOCK_NOT_FOUND);
    cek("B0 ditolak", checkBlock(&workspace, createID('B', 0), true) == BLOCK_NOT_FOUND);
    cek("blok TEXT dan counter tetap", getBlockType(text) == BLOCK_TEXT
        && !isBlockChecked(text) && strequal(getBlockText(text), "Catatan")
        && getNextBlock(&workspace.counter) == 3 && !workspace.dirty);
    workspaceDestroy(&workspace);
}

int main(void) {
    testAddBlock();
    testAddBlockTolak();
    testCounterBlock();
    testEditBlock();
    testCheckBlock();
    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
