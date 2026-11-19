#include "adt/header/sederhana/string.h"
#include "fitur/header/perintah.h"
#include "fitur/header/sysInit.h"
#include "fitur/header/workspace.h"
#include "io/header/display.h"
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
        while (result == CMD_CONTINUE) {
            printPrompt();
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
    printGoodbye();
    return 0;
}
