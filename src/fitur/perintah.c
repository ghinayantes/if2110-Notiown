#include "fitur/header/perintah.h"

#include <stdio.h>

#include "adt/header/sederhana/string.h"
#include "io/header/input.h"
#include "fitur/header/page_cmd.h"

/* Handler mengembalikan true jika data workspace berubah */
typedef boolean (*CommandHandler)(Workspace *workspace);

typedef struct {
    const char *name;
    const char *description;
    CommandHandler handler;
} CommandEntry;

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
    {"HELP", "melihat daftar perintah", runHelp},
    {"PAGEADD", "membuat halaman", commandPageAdd},
    {"PAGETITLE", "mengganti judul halaman", commandPageTitle},
    {"PAGEVIEW", "melihat halaman", commandPageView},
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
        printf("Kembali ke NangorNotes.\n");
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
            if (COMMANDS[i].handler(workspace)) workspace->dirty = true;
            return CMD_CONTINUE;
        }
    }
    printf("Perintah %s tidak dikenal. Ketik HELP untuk melihat daftar perintah.\n", name);
    return CMD_CONTINUE;
}
