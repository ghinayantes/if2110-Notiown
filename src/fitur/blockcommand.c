#include "fitur/header/blockcommand.h"
#include "fitur/header/blockfitur.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "io/header/input.h"

#include <stdio.h>

static boolean inputMarked(void) {
    if (currentChar == MARK) return true;
    puts("Input harus diakhiri ';'.");
    return false;
}

static boolean readCommandWord(const char *prompt, char *buf) {
    return promptWord(prompt, buf) && inputMarked();
}

static boolean readPageId(const Workspace *workspace, ID *pageId) {
    char buf[MAX_LEN + 1];

    if (!readCommandWord("Masukkan ID halaman:", buf) ||
        !parseIDPrefix(buf, 'P', pageId) || pageId->angka < 1) {
        puts("ID halaman tidak valid; gunakan P1 dan seterusnya, bukan P0.");
        return false;
    }
    if (findBlocksByPage(workspace, *pageId) == NULL) {
        printf("Halaman P%d tidak ditemukan.\n", pageId->angka);
        return false;
    }
    return true;
}

static boolean readBlockId(const Workspace *workspace, ID *blockId) {
    char buf[MAX_LEN + 1];

    if (!readCommandWord("Masukkan ID blok:", buf) ||
        !parseIDPrefix(buf, 'B', blockId) || blockId->angka < 1) {
        puts("ID blok tidak valid; gunakan B1 dan seterusnya.");
        return false;
    }
    if (findBlockById(workspace, *blockId) == NULL) {
        printf("Blok B%d tidak ditemukan.\n", blockId->angka);
        return false;
    }
    return true;
}

static boolean readPosition(const char *prompt, int maximum, int *position) {
    char buf[MAX_LEN + 1];

    if (!readCommandWord(prompt, buf) || !strtoint(buf, position) ||
        *position < 1 || *position > maximum) {
        printf("Posisi harus berupa bilangan bulat dari 1 sampai %d.\n", maximum);
        return false;
    }
    return true;
}

static boolean readText(char *text) {
    if (!promptText("Masukkan teks:", text)) {
        printf("Teks blok tidak boleh kosong atau melebihi %d karakter.\n", MAX_LEN);
        return false;
    }
    return inputMarked();
}

static boolean reportStatus(BlockStatus status) {
    switch (status) {
        case BLOCK_OK: return true;
        case BLOCK_PAGE_NOT_FOUND: puts("Halaman pemilik blok tidak ditemukan."); break;
        case BLOCK_NOT_FOUND: puts("Blok tidak ditemukan."); break;
        case BLOCK_POSITION_INVALID: puts("Posisi blok berada di luar rentang."); break;
        case BLOCK_TYPE_INVALID: puts("Tipe blok harus TEXT atau CHECK."); break;
        case BLOCK_TEXT_INVALID: puts("Teks blok kosong, terlalu panjang, atau bukan satu baris."); break;
        case BLOCK_STATUS_INVALID: puts("Status checklist harus TODO atau DONE."); break;
        case BLOCK_NOT_CHECKLIST: puts("CHECK hanya dapat digunakan pada blok CHECK, bukan TEXT."); break;
        case BLOCK_COUNTER_FULL: puts("ID blok sudah habis; blok tidak ditambahkan."); break;
        case BLOCK_ID_EXISTS: puts("ID blok berikutnya sudah terpakai; counter tidak valid."); break;
        default: puts("Operasi blok gagal: memori tidak cukup."); break;
    }
    return false;
}

boolean commandBlockAdd(Workspace *workspace) {
    ID pageId, newId;
    BlockType type;
    int position;
    char buf[MAX_LEN + 1];
    char text[MAX_LEN + 1];
    const LinkedList *blocks;

    if (!readPageId(workspace, &pageId)) return false;
    if (!readCommandWord("Masukkan tipe blok (TEXT/CHECK):", buf) || !parseBlockType(buf, &type)) {
        puts("Tipe blok harus TEXT atau CHECK.");
        return false;
    }
    blocks = findBlocksByPage(workspace, pageId);
    if (!readPosition("Masukkan posisi:", listLength(*blocks) + 1, &position) ||
        !readText(text)) return false;
    if (!reportStatus(addBlock(workspace, pageId, type, position, text, &newId))) return false;
    printf("Blok B%d berhasil ditambahkan%s.\n", newId.angka,
        (type == BLOCK_CHECK) ? " dengan status TODO" : "");
    return true;
}

boolean commandBlockEdit(Workspace *workspace) {
    ID blockId;
    char text[MAX_LEN + 1];
    boolean changed;

    if (!readBlockId(workspace, &blockId) || !readText(text)) return false;
    changed = !strequal(getBlockText(findBlockById(workspace, blockId)), text);
    if (!reportStatus(editBlock(workspace, blockId, text))) return false;
    printf("Teks B%d berhasil diubah.\n", blockId.angka);
    return changed;
}

boolean commandCheck(Workspace *workspace) {
    ID blockId;
    Block *block;
    char buf[MAX_LEN + 1];
    boolean checked, changed;

    if (!readBlockId(workspace, &blockId)) return false;
    block = findBlockById(workspace, blockId);
    if (!isCheckBlock(block)) return reportStatus(BLOCK_NOT_CHECKLIST);
    if (!readCommandWord("Masukkan status (TODO/DONE):", buf) || !parseBlockStatus(buf, &checked)) {
        puts("Status checklist harus TODO atau DONE.");
        return false;
    }
    changed = isBlockChecked(block) != checked;
    if (!reportStatus(checkBlock(workspace, blockId, checked))) return false;
    printf("Checklist B%d berhasil ditandai %s.\n", blockId.angka, checked ? "DONE" : "TODO");
    return changed;
}

boolean commandBlockMove(Workspace *workspace) {
    ID blockId;
    Block *block;
    const LinkedList *blocks;
    int position, oldPosition;

    if (!readBlockId(workspace, &blockId)) return false;
    block = findBlockById(workspace, blockId);
    blocks = findBlocksByPage(workspace, getBlockPageId(block));
    if (!readPosition("Masukkan posisi baru:", listLength(*blocks), &position)) return false;
    oldPosition = getBlockPosition(workspace, blockId);
    if (!reportStatus(moveBlock(workspace, blockId, position))) return false;
    printf("B%d berhasil dipindahkan.\n", blockId.angka);
    return oldPosition != position;
}

boolean commandBlockDelete(Workspace *workspace) {
    ID blockId;

    if (!readBlockId(workspace, &blockId)) return false;
    if (!reportStatus(deleteBlock(workspace, blockId))) return false;
    printf("Blok B%d berhasil dihapus.\n", blockId.angka);
    return true;
}

boolean commandUndo(Workspace *workspace) {
    BlockStatus status;

    if (!inputMarked()) return false;
    status = undoBlock(workspace);
    if (status == BLOCK_HISTORY_EMPTY) {
        puts("Riwayat undo kosong.");
        return false;
    }
    if (!reportStatus(status)) return false;
    puts("Perubahan blok terakhir berhasil dibatalkan.");
    return true;
}

boolean commandRedo(Workspace *workspace) {
    BlockStatus status;

    if (!inputMarked()) return false;
    status = redoBlock(workspace);
    if (status == BLOCK_HISTORY_EMPTY) {
        puts("Riwayat redo kosong.");
        return false;
    }
    if (!reportStatus(status)) return false;
    puts("Perubahan blok berhasil diterapkan kembali.");
    return true;
}
