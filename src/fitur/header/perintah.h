#ifndef PERINTAH_H
#define PERINTAH_H

#include "boolean.h"
#include "fitur/header/workspace.h"

typedef enum {
    CMD_CONTINUE,
    CMD_QUIT
} CommandResult;

/* Menjalankan perintah bernama name (tanpa membedakan huruf besar/kecil)
   terhadap workspace. Perintah yang tidak dikenal dilaporkan tanpa mengubah data.
   Mengembalikan CMD_QUIT jika program harus berhenti */
CommandResult runCommand(Workspace *workspace, const char *name);

/* HELP */
void commandHelp(void);

/* NEW. Mengembalikan true jika workspace benar-benar dikosongkan */
boolean commandNew(Workspace *workspace);

/* QUIT. Mengembalikan true jika pengguna jadi keluar */
boolean commandQuit(const Workspace *workspace);

#endif
