#include "adt/header/sederhana/string.h"
#include "fitur/header/perintah.h"
#include "fitur/header/sysInit.h"
#include "fitur/header/workspace.h"
#include "io/header/input.h"

#include <stdio.h>

int main(void) {
    Workspace workspace;
    char name[MAX_LEN + 1];
    InputStatus status;
    CommandResult result = CMD_CONTINUE;

    if (!workspaceInit(&workspace)) {
        printf("Program gagal dimulai: memori tidak cukup.\n");
        workspaceDestroy(&workspace);
        return 1;
    }

    if (initializeNotes(&workspace)) {
        printf("Ketik HELP; untuk melihat daftar perintah.\n");

        while (result == CMD_CONTINUE) {
            printf(">>> ");
            status = readWord(name);
            if (status == INPUT_EOF) break;
            if (status == INPUT_INVALID) {
                printf("Perintah harus berupa satu kata yang diakhiri ';'.\n");
            } else {
                result = runCommand(&workspace, name);
            }
        }
    }

    workspaceDestroy(&workspace);
    printf("Sampai jumpa!\n");
    return 0;
}
