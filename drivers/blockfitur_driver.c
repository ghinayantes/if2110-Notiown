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

int main(void) {
    testAddBlock();
    testAddBlockTolak();
    testCounterBlock();
    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
