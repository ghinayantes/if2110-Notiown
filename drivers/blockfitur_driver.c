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

/* Mengecek perpindahan kedua arah tanpa mengganti blok atau halaman pemilik. */
static void testMoveBlock(void) {
    Workspace workspace;
    ID id;
    Block *block;
    int awal[] = {1, 2, 3};
    int akhir[] = {2, 3, 1};
    int tengah[] = {1, 3, 2};
    int halamanDua[] = {4};

    printf("== BLOCKMOVE ==\n");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan empat blok di dua halaman", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "Pertama", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 1), BLOCK_CHECK, 2, "Checklist", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 1), BLOCK_TEXT, 3, "Terakhir", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 2), BLOCK_TEXT, 1, "Halaman lain", &id) == BLOCK_OK);
    checkBlock(&workspace, createID('B', 2), true);
    block = findBlockById(&workspace, createID('B', 2));
    cek("pindah awal ke akhir", moveBlock(&workspace, createID('B', 1), 3) == BLOCK_OK
        && urutanSesuai(&workspace, 1, akhir, 3));
    cek("pindah akhir ke awal", moveBlock(&workspace, createID('B', 1), 1) == BLOCK_OK
        && urutanSesuai(&workspace, 1, awal, 3));
    cek("pindah tengah ke kanan", moveBlock(&workspace, createID('B', 2), 3) == BLOCK_OK
        && urutanSesuai(&workspace, 1, tengah, 3));
    cek("pindah tengah ke kiri", moveBlock(&workspace, createID('B', 2), 2) == BLOCK_OK
        && urutanSesuai(&workspace, 1, awal, 3));
    cek("lookup posisi mengikuti urutan", getBlockPosition(&workspace, createID('B', 2)) == 2);
    cek("blok tetap objek yang sama beserta statusnya", block != NULL
        && findBlockById(&workspace, createID('B', 2)) == block && isBlockChecked(block)
        && getBlockPageId(block).angka == 1 && strequal(getBlockText(block), "Checklist"));
    workspace.dirty = false;
    cek("posisi sama berhasil tanpa dirty", moveBlock(&workspace, createID('B', 2), 2)
        == BLOCK_OK && !workspace.dirty);
    cek("posisi 0 ditolak", moveBlock(&workspace, createID('B', 2), 0) == BLOCK_POSITION_INVALID);
    cek("posisi negatif ditolak", moveBlock(&workspace, createID('B', 2), -1) == BLOCK_POSITION_INVALID);
    cek("posisi n+1 ditolak", moveBlock(&workspace, createID('B', 2), 4) == BLOCK_POSITION_INVALID);
    cek("posisi sangat besar ditolak", moveBlock(&workspace, createID('B', 2),
        MAX_INT) == BLOCK_POSITION_INVALID);
    cek("blok tidak tersedia ditolak", moveBlock(&workspace, createID('B', 99), 1) == BLOCK_NOT_FOUND);
    cek("lookup posisi blok tidak tersedia menghasilkan 0",
        getBlockPosition(&workspace, createID('B', 99)) == 0);
    cek("list, counter, dan dirty tetap setelah penolakan", urutanSesuai(&workspace, 1, awal, 3)
        && urutanSesuai(&workspace, 2, halamanDua, 1)
        && getNextBlock(&workspace.counter) == 5 && !workspace.dirty);
    workspaceDestroy(&workspace);
}

/* Mengecek hapus node dan storage tanpa memakai ulang ID yang sudah dihapus. */
static void testDeleteBlock(void) {
    Workspace workspace;
    ID id;
    int tiga[] = {1, 3, 4};
    int dua[] = {1, 3};
    int satu[] = {3};
    int halamanDua[] = {5};
    int i;

    printf("== BLOCKDELETE ==\n");
    if (!setupWorkspace(&workspace)) return;
    for (i = 1; i <= 4; i++) {
        cek("siapkan blok P1", addBlock(&workspace, createID('P', 1),
            BLOCK_TEXT, i, "Catatan", &id) == BLOCK_OK);
    }
    cek("siapkan blok P2", addBlock(&workspace, createID('P', 2),
        BLOCK_CHECK, 1, "Halaman lain", &id) == BLOCK_OK);
    workspace.dirty = false;
    cek("hapus tengah B2", deleteBlock(&workspace, createID('B', 2)) == BLOCK_OK);
    cek("B2 hilang dari lookup dan list", findBlockById(&workspace, createID('B', 2)) == NULL
        && getBlockPosition(&workspace, createID('B', 2)) == 0
        && urutanSesuai(&workspace, 1, tiga, 3) && workspace.dirty);
    cek("hapus akhir B4", deleteBlock(&workspace, createID('B', 4)) == BLOCK_OK
        && urutanSesuai(&workspace, 1, dua, 2));
    cek("hapus awal B1", deleteBlock(&workspace, createID('B', 1)) == BLOCK_OK
        && urutanSesuai(&workspace, 1, satu, 1));
    cek("hapus satu-satunya blok P1", deleteBlock(&workspace, createID('B', 3)) == BLOCK_OK
        && urutanSesuai(&workspace, 1, NULL, 0));
    cek("blok P2 dan storage-nya tetap", urutanSesuai(&workspace, 2, halamanDua, 1)
        && workspace.blockStorage != NULL && workspace.blockStorage->next == NULL
        && getBlockId(&workspace.blockStorage->data).angka == 5);
    cek("counter tidak turun setelah penghapusan", getNextBlock(&workspace.counter) == 6);
    workspace.dirty = false;
    cek("hapus ID yang sudah terhapus ditolak",
        deleteBlock(&workspace, createID('B', 2)) == BLOCK_NOT_FOUND);
    cek("ID invalid ditolak", deleteBlock(&workspace, createID('P', 5)) == BLOCK_NOT_FOUND
        && deleteBlock(&workspace, createID('B', 0)) == BLOCK_NOT_FOUND);
    cek("penolakan tidak mengubah dirty", !workspace.dirty);
    cek("blok baru menggunakan B6, bukan ID lama", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 1, "Baru", &id) == BLOCK_OK && id.angka == 6);
    cek("hapus seluruh storage tersisa", deleteBlock(&workspace, createID('B', 5)) == BLOCK_OK
        && deleteBlock(&workspace, createID('B', 6)) == BLOCK_OK && workspace.blockStorage == NULL);
    workspaceDestroy(&workspace);
}

/* Mengecek blok hasil LOAD, teks MAX_LEN, dan counter yang menunjuk ID terpakai. */
static void testLoadedBlock(void) {
    Workspace workspace;
    Block loaded;
    Block *block;
    ID id = createID('B', 77);
    char text[MAX_LEN + 1];
    int harap[] = {42};
    int i;

    printf("== blok hasil LOAD dan batas teks ==\n");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan B40 hasil LOAD", createBlock(createID('B', 40), createID('P', 1),
        BLOCK_CHECK, "Checklist dimuat", &loaded) && setBlockChecked(&loaded, true)
        && workspaceAddBlock(&workspace, loaded, 1));
    createCounter(1, 3, 41, 1, &workspace.counter);
    cek("edit blok hasil LOAD", editBlock(&workspace, createID('B', 40), "Teks baru") == BLOCK_OK);
    block = findBlockById(&workspace, createID('B', 40));
    cek("status hasil LOAD tetap DONE", block != NULL && isBlockChecked(block));
    workspace.dirty = false;
    cek("move posisi sama pada blok hasil LOAD tidak dirty",
        moveBlock(&workspace, createID('B', 40), 1) == BLOCK_OK && !workspace.dirty);
    for (i = 0; i < MAX_LEN; i++) text[i] = 'a';
    text[MAX_LEN] = '\0';
    cek("teks tepat MAX_LEN diterima dan memakai counter LOAD",
        addBlock(&workspace, createID('P', 2), BLOCK_TEXT, 1, text, &id) == BLOCK_OK
        && id.angka == 41);
    block = findBlockById(&workspace, createID('B', 41));
    cek("teks tidak terpotong", block != NULL && strlength(getBlockText(block)) == MAX_LEN);
    cek("hapus blok hasil LOAD", deleteBlock(&workspace, createID('B', 40)) == BLOCK_OK);
    cek("ID hasil LOAD yang dihapus tidak dipakai ulang",
        addBlock(&workspace, createID('P', 1), BLOCK_TEXT, 1, "Baru", &id) == BLOCK_OK
        && id.angka == 42);
    createCounter(1, 3, 41, 1, &workspace.counter);
    workspace.dirty = false;
    id = createID('B', 77);
    cek("counter menunjuk ID yang masih terpakai ditolak",
        addBlock(&workspace, createID('P', 1), BLOCK_TEXT, 2, "Duplikat", &id) == BLOCK_ID_EXISTS);
    cek("penolakan tidak mengubah list, counter, dirty, atau ID output",
        urutanSesuai(&workspace, 1, harap, 1) && getNextBlock(&workspace.counter) == 41
        && !workspace.dirty && id.angka == 77);
    workspaceDestroy(&workspace);
}

/* B04: tiga jenis aksi, urutan LIFO, redo, serta pembatalan riwayat. */
static void testUndoRedoBlock(void) {
    Workspace workspace;
    ID id;
    ID b1 = createID('B', 1), b2 = createID('B', 2), b3 = createID('B', 3);
    int awal[] = {1, 2};
    int pindah[] = {2, 1};
    BlockHistoryEntry *undoTop, *redoTop;

    printf("== B04: UNDO/REDO perubahan blok ==\n");
    if (!setupWorkspace(&workspace)) return;
    cek("siapkan tiga blok untuk riwayat",
        addBlock(&workspace, createID('P', 1), BLOCK_TEXT, 1, "Awal", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 1), BLOCK_CHECK, 2, "Tugas", &id) == BLOCK_OK
        && addBlock(&workspace, createID('P', 2), BLOCK_TEXT, 1, "Lain", &id) == BLOCK_OK);
    workspace.dirty = false;
    cek("UNDO/REDO kosong tidak mengubah dirty", undoBlock(&workspace) == BLOCK_HISTORY_EMPTY
        && redoBlock(&workspace) == BLOCK_HISTORY_EMPTY && !workspace.dirty);
    cek("rekam EDIT, MOVE, CHECK, dan EDIT halaman lain",
        editBlock(&workspace, b1, "Baru") == BLOCK_OK
        && moveBlock(&workspace, b2, 1) == BLOCK_OK
        && checkBlock(&workspace, b2, true) == BLOCK_OK
        && editBlock(&workspace, b3, "Lain baru") == BLOCK_OK);
    cek("UNDO terakhir lintas halaman", undoBlock(&workspace) == BLOCK_OK
        && strequal(getBlockText(findBlockById(&workspace, b3)), "Lain"));
    cek("UNDO CHECK mengembalikan TODO", undoBlock(&workspace) == BLOCK_OK
        && !isBlockChecked(findBlockById(&workspace, b2)));
    cek("UNDO MOVE mengembalikan urutan", undoBlock(&workspace) == BLOCK_OK
        && urutanSesuai(&workspace, 1, awal, 2));
    cek("UNDO EDIT mengembalikan teks", undoBlock(&workspace) == BLOCK_OK
        && strequal(getBlockText(findBlockById(&workspace, b1)), "Awal"));
    cek("UNDO habis", undoBlock(&workspace) == BLOCK_HISTORY_EMPTY);
    workspace.dirty = false;
    cek("REDO EDIT mengubah teks dan dirty", redoBlock(&workspace) == BLOCK_OK
        && strequal(getBlockText(findBlockById(&workspace, b1)), "Baru") && workspace.dirty);
    cek("REDO MOVE mengubah urutan", redoBlock(&workspace) == BLOCK_OK
        && urutanSesuai(&workspace, 1, pindah, 2));
    cek("REDO CHECK mengembalikan DONE", redoBlock(&workspace) == BLOCK_OK
        && isBlockChecked(findBlockById(&workspace, b2)));
    cek("REDO EDIT halaman lain", redoBlock(&workspace) == BLOCK_OK
        && strequal(getBlockText(findBlockById(&workspace, b3)), "Lain baru"));
    cek("REDO habis", redoBlock(&workspace) == BLOCK_HISTORY_EMPTY);
    cek("identitas, pemilik, tipe dan counter tetap", getNextBlock(&workspace.counter) == 4
        && getBlockPageId(findBlockById(&workspace, b2)).angka == 1
        && isCheckBlock(findBlockById(&workspace, b2))
        && strequal(getBlockText(findBlockById(&workspace, b2)), "Tugas"));

    undoBlock(&workspace);
    undoTop = workspace.undo.top;
    redoTop = workspace.redo.top;
    workspace.dirty = false;
    cek("aksi tanpa perubahan tidak menambah riwayat", editBlock(&workspace, b1, "Baru") == BLOCK_OK
        && moveBlock(&workspace, b2, 1) == BLOCK_OK && checkBlock(&workspace, b2, true) == BLOCK_OK
        && workspace.undo.top == undoTop && workspace.redo.top == redoTop && !workspace.dirty);
    cek("input invalid tidak menghapus riwayat", editBlock(&workspace, b1, "") == BLOCK_TEXT_INVALID
        && moveBlock(&workspace, b2, 99) == BLOCK_POSITION_INVALID
        && checkBlock(&workspace, b1, true) == BLOCK_NOT_CHECKLIST
        && workspace.undo.top == undoTop && workspace.redo.top == redoTop && !workspace.dirty);
    cek("perubahan baru mengosongkan redo", editBlock(&workspace, b1, "Cabang baru") == BLOCK_OK
        && redoBlock(&workspace) == BLOCK_HISTORY_EMPTY);
    cek("cabang baru masih dapat di-UNDO", undoBlock(&workspace) == BLOCK_OK
        && strequal(getBlockText(findBlockById(&workspace, b1)), "Baru"));
    cek("BLOCKADD gagal tidak menghapus riwayat", addBlock(&workspace, createID('P', 99),
        BLOCK_TEXT, 1, "Gagal", &id) == BLOCK_PAGE_NOT_FOUND
        && workspace.undo.top != NULL && workspace.redo.top != NULL);
    cek("BLOCKADD berhasil membersihkan kedua stack", addBlock(&workspace, createID('P', 1),
        BLOCK_TEXT, 3, "Tambahan", &id) == BLOCK_OK
        && workspace.undo.top == NULL && workspace.redo.top == NULL);
    editBlock(&workspace, b1, "Akhir");
    cek("BLOCKDELETE gagal mempertahankan riwayat", deleteBlock(&workspace, createID('B', 99))
        == BLOCK_NOT_FOUND && workspace.undo.top != NULL);
    cek("BLOCKDELETE berhasil membersihkan riwayat", deleteBlock(&workspace, b2) == BLOCK_OK
        && undoBlock(&workspace) == BLOCK_HISTORY_EMPTY
        && redoBlock(&workspace) == BLOCK_HISTORY_EMPTY);
    editBlock(&workspace, b1, "Selesai");
    workspaceDestroy(&workspace);
    cek("penghancuran Workspace membebaskan kedua stack",
        workspace.undo.top == NULL && workspace.redo.top == NULL);
}

int main(void) {
    testAddBlock();
    testAddBlockTolak();
    testCounterBlock();
    testEditBlock();
    testCheckBlock();
    testMoveBlock();
    testDeleteBlock();
    testLoadedBlock();
    testUndoRedoBlock();
    printf("\nHasil: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}
