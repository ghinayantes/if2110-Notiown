#include "fitur/sysInit.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "adt/header/sederhana/string.h"
#include <stdio.h>
#include <sys/stat.h>

#define MAX_PATH 512

boolean isFolderFound(const char *path) {
    struct stat info;

    if (path == NULL || stat(path, &info) != 0) {
        return false;
    }

    return S_ISDIR(info.st_mode);
}

boolean isConfigComplete(const char *path) {
    const char *files[] = {
        "workspace.csv",
        "pages.csv",
        "blocks.csv",
        "links.csv",
        "tags.csv",
        "page_tags.csv"
    };

    char fullPath[MAX_PATH];
    int i;
    int length;
    FILE *file;

    if (!isFolderFound(path)) {
        return false;
    }

    for (i = 0; i < 6; i++) {
        length = snprintf(fullPath, sizeof(fullPath),
                          "%s/%s", path, files[i]);

        if (length < 0 || length >= (int)sizeof(fullPath)) {
            return false;
        }

        file = fopen(fullPath, "r");

        if (file == NULL) {
            return false;
        }

        fclose(file);
    }

    return true;
}

boolean readConfigPath(char *path) {
    int length = 0;
    boolean overflow = false;

    if (path == NULL) {
        return false;
    }

    START();

    while (currentChar == '\n' || currentChar == '\r') {
        START();
    }

    while (!EOP) {
        if (currentChar == '\n' || currentChar == '\r') {
            path[0] = '\0';
            return false;
        }

        if (length < MAX_CONFIG_PATH - 1) {
            path[length++] = (char)currentChar;
        } else {
            overflow = true;
        }

        ADV();
    }

    path[length] = '\0';

    if (currentChar != MARK || length == 0 || overflow) {
        return false;
    }

    return true;
}

boolean loadWorkspaceCounter(const char *path, Workspace *workspace) {
    char fullPath[MAX_CONFIG_PATH];
    const char *headers[4] = {
        "schema_version",
        "next_page_id",
        "next_block_id",
        "next_tag_id"
    };

    FILE *file;
    CSVField field;
    CSVStatus status;
    int values[4];
    int i;
    int length;
    IDCounter tempCounter;
    boolean valid = true;

    if (path == NULL || workspace == NULL) {
        return false;
    }

    length = snprintf(fullPath, sizeof(fullPath),
                      "%s/workspace.csv", path);

    if (length < 0 || length >= (int)sizeof(fullPath)) {
        return false;
    }

    file = fopen(fullPath, "r");
    if (file == NULL) {
        return false;
    }

    STARTFILE(file);

    for (i = 0; i < 4 && valid; i++) {
        status = READCSVFIELD(&field);

        if (!strequal(field.contents, headers[i]) || (i < 3 && status != CSV_COMMA) || (i == 3 && status != CSV_EOL && status != CSV_EOF)) {
            valid = false;
        }
    }

    for (i = 0; i < 4 && valid; i++) {
        status = READCSVFIELD(&field);

        if ((i < 3 && status != CSV_COMMA) || (i == 3 && status != CSV_EOL && status != CSV_EOF) || !strtoint(field.contents, &values[i])) {
            valid = false;
        }
    }

    if (valid && !EOP) {
        valid = false;
    }

    if (valid) {
        valid = createCounter(values[0], values[1],
                              values[2], values[3],
                              &tempCounter);
    }

    fclose(file);

    if (!valid) {
        return false;
    }

    workspace->counter = tempCounter;
    return true;
}
