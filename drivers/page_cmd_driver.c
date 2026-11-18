

#include <stdio.h>
#include <stdlib.h>

#include "fitur/journal.h"
#include "fitur/page_cmd.h"
#include "io/input.h"
#include "adt/header/sederhana/block.h"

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

static void testJournal(void) {
    Journal j;
    ID id = createID('P', 0);
    Page *p;

    printf("== Journal: PAGEADD ==\n");
    cek("createJournal berhasil", createJournal(&j));
    cek("P0 adalah parent valid", journalIsValidParent(&j, createID('P', 0)));
    cek("P0 bukan Page", journalFindPage(&j, createID('P', 0)) == NULL);
    cek("jurnal baru tidak dirty", !j.dirty);

    cek("tambah P1 di P0", journalAddPage(&j, createID('P', 0), "Jurnal Anomali", &id) == JOURNAL_OK
        && isEqualID(id, createID('P', 1)));
    cek("counter halaman jadi 2", getNextPage(&j.counter) == 2);
    cek("jurnal dirty setelah tambah", j.dirty);
    p = journalFindPage(&j, createID('P', 1));
    cek("P1 dapat dicari", p != NULL && strequal(getPageTitle(p), "Jurnal Anomali")
        && isEqualID(getParentId(p), createID('P', 0)));
    cek("P1 terdaftar di graph", findVertex(j.links, 1) != NULL);
    cek("P1 terdaftar di multilist", findPageHeader(&j.pageTags, createID('P', 1)) != NULL);
    cek("blok P1 kosong", isListEmpty(*getPageBlocks(p)));

    cek("tambah subhalaman P2 di P1", journalAddPage(&j, createID('P', 1), "Koordinat", &id) == JOURNAL_OK
        && isEqualID(id, createID('P', 2)));
    cek("judul sama boleh (P3)", journalAddPage(&j, createID('P', 0), "Koordinat", &id) == JOURNAL_OK
        && isEqualID(id, createID('P', 3)));

    id = createID('P', 77);
    cek("tolak parent P99", journalAddPage(&j, createID('P', 99), "X", &id) == JOURNAL_PARENT_NOT_FOUND);
    cek("tolak judul kosong", journalAddPage(&j, createID('P', 0), "", &id) == JOURNAL_INVALID_TITLE);
    cek("tolak judul spasi", journalAddPage(&j, createID('P', 0), "   ", &id) == JOURNAL_INVALID_TITLE);
    cek("tolak parent ber-prefix T", journalAddPage(&j, createID('T', 1), "X", &id) == JOURNAL_PARENT_NOT_FOUND);
    cek("gagal tidak menaikkan counter", getNextPage(&j.counter) == 4);
    cek("gagal tidak mengisi newId", isEqualID(id, createID('P', 77)));
    cek("insert ID terpakai ditolak", journalInsertPage(&j, createID('P', 1), createID('P', 0), "X") == JOURNAL_ID_TAKEN);
    cek("halaman berikutnya tetap P4", journalAddPage(&j, createID('P', 2), "Dalam", &id) == JOURNAL_OK
        && isEqualID(id, createID('P', 4)));

    clearJournal(&j);
    cek("clearJournal mengosongkan tree", j.pages.root == NULL);
    cek("clearJournal mengosongkan graph", isGraphEmpty(j.links));
    cek("clearJournal mengosongkan multilist", isMultilistEmpty(&j.pageTags));
}

/* Menambah blok ke akhir halaman (pengganti sementara F05) */
static void addSampleBlock(Journal *j, int blockNum, int pageNum, BlockType type,
                           const char *text, boolean done) {
    Block *b = malloc(sizeof *b);
    Page *p = journalFindPage(j, createID('P', pageNum));

    if (b == NULL || p == NULL
        || !createBlock(createID('B', blockNum), createID('P', pageNum), type, text, b)) {
        free(b);
        return;
    }
    if (done) {
        setBlockChecked(b, true);
    }
    if (!insertList(getPageBlocks(p), b, listLength(*getPageBlocks(p)) + 1)) {
        free(b);
    }
}

static boolean buildSample(Journal *j) {
    if (!createJournal(j)) {
        return false;
    }
    journalInsertPage(j, createID('P', 1), createID('P', 0), "Jurnal Anomali");
    journalInsertPage(j, createID('P', 2), createID('P', 0), "Rencana Mebel");
    journalInsertPage(j, createID('P', 3), createID('P', 1), "Portal Kampus");
    createCounter(1, 4, 4, 3, &j->counter);

    addSampleBlock(j, 1, 1, BLOCK_TEXT, "Portal ditemukan.", false);
    addSampleBlock(j, 2, 3, BLOCK_CHECK, "Periksa koordinat", true);
    addSampleBlock(j, 3, 3, BLOCK_CHECK, "Bawa senter", false);

    addEdge(&j->links, 2, 3);
    addEdge(&j->links, 3, 1);

    addTagHeader(&j->pageTags, createID('T', 1));
    addTagHeader(&j->pageTags, createID('T', 2));
    addRelation(&j->pageTags, createID('P', 1), createID('T', 1));
    addRelation(&j->pageTags, createID('P', 2), createID('T', 2));
    addRelation(&j->pageTags, createID('P', 3), createID('T', 1));
    j->dirty = false;
    return true;
}

static void repl(void) {
    Journal j;
    char cmd[32];
    InputStatus status;

    if (!buildSample(&j)) {
        printf("Gagal membangun jurnal contoh.\n");
        return;
    }
    printf("\n== REPL F02 (data sample-data/jurnal) ==\n");
    while (true) {
        printf(">>> ");
        fflush(stdout);
        status = readWord(cmd, (int)sizeof cmd);
        if (status == INPUT_EOF) {
            printf("\n");
            break;
        }
        if (status != INPUT_OK) {
            printf("Perintah tidak dikenali.\n");
        } else if (strequal(cmd, "PAGEADD")) {
            cmdPageAdd(&j);
        } else if (strequal(cmd, "PAGETITLE")) {
            cmdPageTitle(&j);
        } else if (strequal(cmd, "PAGEVIEW")) {
            cmdPageView(&j);
        } else if (strequal(cmd, "QUIT")) {
            break;
        } else {
            printf("Perintah %s tidak dikenali.\n", cmd);
        }
    }
    clearJournal(&j);
}

int main(void) {
    testJournal();
    printf("Hasil: %d lulus, %d gagal\n", lulus, gagal);
    repl();
    return gagal == 0 ? 0 : 1;
}
