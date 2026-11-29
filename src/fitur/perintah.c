#include "adt/header/sederhana/string.h"
#include "fitur/header/perintah.h"
#include "fitur/header/tagcommand.h"
#include "fitur/header/page_cmd.h"
#include "fitur/header/blockcommand.h"
#include "fitur/header/blockfitur.h"
#include "fitur/header/pagemovecommand.h"
#include "fitur/header/linkcommand.h"
#include "io/header/input.h"
#include "fitur/header/hierarchycommand.h"
#include "fitur/header/savecommand.h"
#include "fitur/header/searchcommand.h"
#include "fitur/header/linkpathcommand.h"
#include "fitur/header/keywordcommand.h"
#include "fitur/header/advancedsearchcommand.h"
#include "fitur/header/encryptedcommand.h"

#include <stdio.h>

/* Handler mengembalikan true jika data workspace berubah */
typedef boolean (*CommandHandler)(Workspace *workspace);

typedef struct {
    const char *name;
    const char *description;
    CommandHandler handler;
} CommandEntry;

static boolean runTagAdd(Workspace *workspace) {
    return commandTagAdd(&workspace->tags, &workspace->counter);
}

static boolean runTagDelete(Workspace *workspace) {
    return commandTagDelete(&workspace->tags);
}

static boolean runTagList(Workspace *workspace) {
    commandTagList(&workspace->tags);
    return false;
}

static boolean runTag(Workspace *workspace) {
    return commandTag(&workspace->tags, &workspace->pages);
}

static boolean runUntag(Workspace *workspace) {
    return commandUntag(&workspace->tags, &workspace->pages);
}

static boolean runPageTags(Workspace *workspace) {
    commandPageTags(&workspace->tags, &workspace->pages);
    return false;
}

static boolean runTagPages(Workspace *workspace) {
    commandTagPages(&workspace->tags, &workspace->pages);
    return false;
}


static boolean runHelp(Workspace *workspace) {
    (void)workspace;
    commandHelp();
    return false;
}

/* NEW mengganti workspace dengan yang kosong, jadi dirty diatur oleh workspaceInit */
static boolean runNew(Workspace *workspace) {
    commandNew(workspace);
    return false;
}

/* QUIT ditangani langsung oleh runCommand */
static const CommandEntry COMMANDS[] = {
    {"TAGADD", "membuat tag", runTagAdd},
    {"TAGDELETE", "menghapus tag dari katalog dan seluruh halaman", runTagDelete},
    {"TAGLIST", "melihat katalog tag", runTagList},
    {"TAG", "memasang tag pada halaman", runTag},
    {"UNTAG", "melepas tag dari halaman", runUntag},
    {"PAGETAGS", "melihat tag suatu halaman", runPageTags},
    {"TAGPAGES", "melihat halaman pemakai tag", runTagPages},
    {"HELP", "melihat daftar perintah", runHelp},
    {"PAGEADD", "membuat halaman", commandPageAdd},
    {"PAGETITLE", "mengganti judul halaman", commandPageTitle},
    {"TREE", "menampilkan hierarki halaman", commandTree},
    {"PATH", "menampilkan jalur menuju halaman", commandPath},
    {"PAGESTATS", "menampilkan statistik subtree halaman", commandPageStats},
    {"PAGEVIEW", "melihat halaman", commandPageView},
    {"PAGEMOVE", "memindahkan halaman beserta subhalamannya", commandPageMove},
    {"PAGEDELETE", "menghapus halaman beserta subhalaman dan bloknya", commandPageDelete},
    {"BLOCKADD", "menyisipkan blok TEXT atau CHECK", commandBlockAdd},
    {"BLOCKEDIT", "mengganti teks blok", commandBlockEdit},
    {"BLOCKMOVE", "memindahkan posisi blok pada halaman yang sama", commandBlockMove},
    {"BLOCKDELETE", "menghapus blok", commandBlockDelete},
    {"CHECK", "mengubah status checklist menjadi TODO atau DONE", commandCheck},
    {"UNDO", "membatalkan perubahan BLOCKEDIT, BLOCKMOVE, atau CHECK terakhir", commandUndo},
    {"REDO", "menerapkan kembali perubahan blok yang dibatalkan", commandRedo},
    {"SAVE", "menyimpan jurnal ke folder", commandSave},
    {"LOAD", "memuat jurnal dari folder", commandLoad},
    {"SAVE_ENCRYPTED", "menyimpan jurnal terenkripsi", commandSaveEncrypted},
    {"LOAD_ENCRYPTED", "memuat jurnal terenkripsi", commandLoadEncrypted},
    {"LINK", "menautkan halaman sumber ke halaman tujuan", commandLink},
    {"UNLINK", "menghapus link berarah antarahalaman", commandUnlink},
    {"LINKS", "melihat halaman yang dirujuk", commandLinks},
    {"BACKLINKS", "melihat halaman yang merujuk", commandBacklinks},
    {"LINKPATH", "mencari jalur link terpendek antarhalaman", commandLinkPath},
    {"SEARCH", "mencari halaman dari sebagian judul", commandSearch},
    {"SEARCH_PAGE", "mencari halaman berdasarkan prefix judul", commandSearchPage},
    {"SEARCH_TAG", "mencari tag berdasarkan prefix nama", commandSearchTag},
    {"KEYWORDS", "menampilkan kata yang paling sering muncul", commandKeyword},
    {"PAGES", "menampilkan seluruh halaman terurut", commandPages},
    {"NEW", "mengosongkan jurnal", runNew},
    {"QUIT", "keluar dari program", NULL},
};

static const int COMMAND_COUNT = (int)(sizeof COMMANDS / sizeof COMMANDS[0]);

void commandHelp(void) {
    int i;
    printf("Daftar perintah:\n");
    for (i = 0; i < COMMAND_COUNT; i++) {
        printf("%-10s - %s\n", COMMANDS[i].name, COMMANDS[i].description);
    }
}

boolean commandNew(Workspace *workspace) {
    if (!promptConfirm("Kosongkan jurnal saat ini? (Y/N)")) {
        printf("Pembuatan jurnal baru dibatalkan.\n");
        return false;
    }
    workspaceDestroy(workspace);
    if (!workspaceInit(workspace)) {
        printf("Jurnal baru gagal dibuat: memori tidak cukup.\n");
        return false;
    }
    printf("Jurnal baru berhasil dibuat.\n");
    return true;
}

boolean commandQuit(const Workspace *workspace) {
    if (workspace->dirty && !promptConfirm("Ada perubahan yang belum disimpan. Tetap keluar? (Y/N)")) {
        printf("Kembali ke Notiown.\n");
        return false;
    }
    return true;
}

CommandResult runCommand(Workspace *workspace, const char *name) {
    int i;
    for (i = 0; i < COMMAND_COUNT; i++) {
        if (strcompcase(name, COMMANDS[i].name) == 0) {
            if (COMMANDS[i].handler == NULL) {
                return commandQuit(workspace) ? CMD_QUIT : CMD_CONTINUE;
            }
            if (COMMANDS[i].handler(workspace)) {
                /* Command lain yang benar-benar mengubah data membatalkan riwayat.
                   NEW/LOAD membuang riwayat lewat penggantian Workspace.
                   SAVE dan command baca mengembalikan false, jadi tetap aman. */
                if (COMMANDS[i].handler != commandBlockEdit &&
                    COMMANDS[i].handler != commandBlockMove &&
                    COMMANDS[i].handler != commandCheck &&
                    COMMANDS[i].handler != commandUndo &&
                    COMMANDS[i].handler != commandRedo) {
                    clearBlockHistory(workspace);
                }
                workspace->dirty = true;
            }
            return CMD_CONTINUE;
        }
    }
    printf("Perintah %s tidak dikenal. Ketik HELP untuk melihat daftar perintah.\n", name);
    return CMD_CONTINUE;
}
