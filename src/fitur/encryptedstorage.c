#define _GNU_SOURCE

#include "fitur/header/encryptedstorage.h"
#include "fitur/header/save.h"
#include "fitur/header/encryption.h"
#include "fitur/header/sysInit.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdint.h>

#define ENCRYPTED_FILE_COUNT 6

static B06Error lastB06Error = B06_OK;

B06Error getB06Error(void) {
    return lastB06Error;
}

static boolean b06Fail(B06Error error) {
    lastB06Error = error;
    return false;
}

typedef boolean (*CSVWriter)(FILE *, const Workspace *);

static const CSVWriter CSV_WRITERS[ENCRYPTED_FILE_COUNT] = {
    writeWorkspaceCSV,
    writePagesCSV,
    writeBlocksCSV,
    writeTagsCSV,
    writeLinksCSV,
    writePageTagsCSV
};

boolean serializeCSVToMemory(
    const Workspace *workspace,
    int index,
    char **buffer,
    size_t *length
) {
    FILE *stream;
    boolean success;

    if (workspace == NULL || buffer == NULL ||
        length == NULL || index < 0 ||
        index >= ENCRYPTED_FILE_COUNT) {
        return false;
    }

    *buffer = NULL;
    *length = 0;

    stream = open_memstream(buffer, length);

    if (stream == NULL) {
        return false;
    }

    success = CSV_WRITERS[index](stream, workspace);

    if (fclose(stream) != 0) {
        success = false;
    }

    if (!success) {
        free(*buffer);
        *buffer = NULL;
        *length = 0;
        return false;
    }

    return true;
}

static const char *ENCRYPTED_FILES[6] = {
    "workspace.csv.enc",
    "pages.csv.enc",
    "blocks.csv.enc",
    "tags.csv.enc",
    "links.csv.enc",
    "page_tags.csv.enc"
};

static uint32_t checksum32(const uint8_t *data, size_t length) {
    uint32_t hash = UINT32_C(2166136261);
    size_t i;

    for (i = 0; i < length; i++) {
        hash ^= data[i];
        hash *= UINT32_C(16777619);
    }

    return hash;
}

static boolean writeU32(FILE *file, uint32_t value) {
    int i;

    for (i = 3; i >= 0; i--) {
        if (fputc((int)((value >> (8 * i)) & 0xff), file) == EOF) {
            return false;
        }
    }

    return true;
}

static boolean writeU64(FILE *file, uint64_t value) {
    int i;

    for (i = 7; i >= 0; i--) {
        if (fputc((int)((value >> (8 * i)) & 0xff), file) == EOF) {
            return false;
        }
    }

    return true;
}

static boolean generateNonce(uint64_t *nonce) {
    FILE *randomFile;
    uint8_t bytes[8];
    size_t i;

    if (nonce == NULL) {
        return false;
    }

    randomFile = fopen("/dev/urandom", "rb");
    if (randomFile == NULL) {
        return false;
    }

    if (fread(bytes, 1, sizeof(bytes), randomFile) != sizeof(bytes)) {
        fclose(randomFile);
        return false;
    }

    fclose(randomFile);

    *nonce = 0;
    for (i = 0; i < sizeof(bytes); i++) {
        *nonce = (*nonce << 8) | bytes[i];
    }

    return true;
}

static boolean ensureDirectory(const char *path) {
    struct stat info;

    if (mkdir(path, 0700) == 0) {
        return true;
    }

    return errno == EEXIST &&
           stat(path, &info) == 0 &&
           S_ISDIR(info.st_mode);
}

static boolean ensureDirectoryTree(const char *folder) {
    char path[1024];
    size_t i;

    if (folder == NULL || folder[0] == '\0') {
        return false;
    }

    for (i = 0; folder[i] != '\0'; i++) {
        if (i >= sizeof(path) - 1) {
            return false;
        }

        path[i] = folder[i];

        if (path[i] == '/' && i > 0 && path[i - 1] != '/') {
            path[i] = '\0';

            if (!ensureDirectory(path)) {
                return false;
            }

            path[i] = '/';
        }
    }

    path[i] = '\0';
    return ensureDirectory(path);
}

boolean saveEncryptedWorkspace(
    const char *folder,
    const Workspace *workspace,
    const uint32_t key[4]
) {
    lastB06Error = B06_OK;
    char filename[1024];
    FILE *file;
    char *plain = NULL;
    uint8_t *cipher = NULL;
    size_t length;
    uint64_t nonce;
    uint32_t checksum;
    int i;
    int pathLength;
    boolean success;

    if (folder == NULL || workspace == NULL || key == NULL ||
        folder[0] == '\0') {
        return b06Fail(B06_INVALID_ARGUMENT);
    }

    if (!ensureDirectoryTree(folder)) {
        return b06Fail(B06_FOLDER_ERROR);
    }

    for (i = 0; i < ENCRYPTED_FILE_COUNT; i++) {
        plain = NULL;
        cipher = NULL;
        length = 0;

        if (!serializeCSVToMemory(workspace, i, &plain, &length)) {
            return b06Fail(B06_SERIALIZE_ERROR);
        }

        cipher = malloc(length == 0 ? 1 : length);
        if (cipher == NULL) {
            free(plain);
            return b06Fail(B06_MEMORY_ERROR);
        }

        if (!generateNonce(&nonce)) {
            free(cipher);
            free(plain);
            return b06Fail(B06_RANDOM_ERROR);
        }

        checksum = checksum32((const uint8_t *)plain, length);

        if (!xteaCTR(
                (const uint8_t *)plain,
                cipher,
                length,
                key,
                nonce)) {
            free(cipher);
            free(plain);
            return b06Fail(B06_ENCRYPT_ERROR);
        }

        pathLength = snprintf(
            filename,
            sizeof(filename),
            "%s/%s",
            folder,
            ENCRYPTED_FILES[i]
        );

        if (pathLength < 0 || pathLength >= (int)sizeof(filename)) {
            free(cipher);
            free(plain);
            return b06Fail(B06_FOLDER_ERROR);
        }

        file = fopen(filename, "wb");
        if (file == NULL) {
            free(cipher);
            free(plain);
            return b06Fail(B06_FILE_WRITE_ERROR);
        }

        success =
            fwrite("NENC", 1, 4, file) == 4 &&
            writeU64(file, nonce) &&
            writeU32(file, checksum) &&
            fwrite(cipher, 1, length, file) == length;

        if (fclose(file) != 0) {
            success = false;
        }

        free(cipher);
        free(plain);

        if (!success) {
            return b06Fail(B06_FILE_WRITE_ERROR);
        }
    }

    return true;
}

static boolean readU32(FILE *file, uint32_t *value) {
    int i, c;

    *value = 0;

    for (i = 0; i < 4; i++) {
        c = fgetc(file);
        if (c == EOF) {
            return false;
        }

        *value = (*value << 8) | (uint32_t)c;
    }

    return true;
}

static boolean readU64(FILE *file, uint64_t *value) {
    int i, c;

    *value = 0;

    for (i = 0; i < 8; i++) {
        c = fgetc(file);
        if (c == EOF) {
            return false;
        }

        *value = (*value << 8) | (uint64_t)c;
    }

    return true;
}

boolean decryptCSVToMemory(
    const char *folder,
    int index,
    const uint32_t key[4],
    char **buffer,
    size_t *length
) {
    lastB06Error = B06_OK;
    char filename[1024];
    char magic[4];
    FILE *file;
    uint8_t *data;
    uint64_t nonce;
    uint32_t storedChecksum;
    long fileSize;
    size_t dataLength;
    int pathLength;
    boolean valid;

    if (folder == NULL || key == NULL ||
        buffer == NULL || length == NULL ||
        index < 0 || index >= ENCRYPTED_FILE_COUNT) {
        return b06Fail(B06_INVALID_ARGUMENT);
    }

    *buffer = NULL;
    *length = 0;

    pathLength = snprintf(
        filename,
        sizeof(filename),
        "%s/%s",
        folder,
        ENCRYPTED_FILES[index]
    );

    if (pathLength < 0 ||
        pathLength >= (int)sizeof(filename)) {
        return b06Fail(B06_FILE_FORMAT_ERROR);
    }

    file = fopen(filename, "rb");
    if (file == NULL) {
        if (errno == ENOENT) {
            return b06Fail(B06_FILE_MISSING);
        }
        return b06Fail(B06_FILE_READ_ERROR);
    }

    valid = false;
    data = NULL;
    lastB06Error = B06_FILE_READ_ERROR;

    if (fseek(file, 0, SEEK_END) != 0) {
        goto cleanup;
    }

    fileSize = ftell(file);

    if (fileSize < 16) {
        lastB06Error = B06_FILE_FORMAT_ERROR;
        goto cleanup;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        goto cleanup;
    }

    if (fread(magic, 1, 4, file) != 4 ||
        magic[0] != 'N' ||
        magic[1] != 'E' ||
        magic[2] != 'N' ||
        magic[3] != 'C') {
        lastB06Error = B06_FILE_FORMAT_ERROR;
        goto cleanup;
    }

    if (!readU64(file, &nonce) ||
        !readU32(file, &storedChecksum)) {
        goto cleanup;
    }

    dataLength = (size_t)(fileSize - 16);

    if (dataLength == SIZE_MAX) {
        goto cleanup;
    }

    data = malloc(dataLength + 1);
    if (data == NULL) {
        lastB06Error = B06_MEMORY_ERROR;
        goto cleanup;
    }

    if (fread(data, 1, dataLength, file) != dataLength) {
        goto cleanup;
    }

    if (!xteaCTR(
            data, data, dataLength, key, nonce)) {
        goto cleanup;
    }

    if (checksum32(data, dataLength) != storedChecksum) {
        lastB06Error = B06_KEY_OR_CORRUPT;
        goto cleanup;
    }

    for (size_t i = 0; i < dataLength; i++) {
        if (data[i] == '\0') {
            lastB06Error = B06_FILE_FORMAT_ERROR;
            goto cleanup;
        }
    }

    data[dataLength] = '\0';

    *buffer = (char *)data;
    *length = dataLength;
    data = NULL;
    valid = true;

cleanup:
    free(data);

    if (fclose(file) != 0) {
        if (valid) {
            free(*buffer);
            *buffer = NULL;
            *length = 0;
        }
        lastB06Error = B06_FILE_READ_ERROR;
        valid = false;
    }

    if (valid) {
        lastB06Error = B06_OK;
    }

    return valid;
}

static const int LOAD_ORDER[6] = {
    0, 1, 3, 2, 4, 5
};

static boolean loadCSVStream(
    int index,
    FILE *stream,
    Workspace *workspace
) {
    switch (index) {
        case 0:
            return loadWorkspaceCounterStream(
                stream, workspace
            );

        case 1:
            return loadWorkspacePagesStream(
                stream, workspace, NULL
            );

        case 2:
            return loadWorkspaceBlocksStream(
                stream, workspace
            );

        case 3:
            return loadWorkspaceTagsStream(
                stream, workspace
            );

        case 4:
            return loadWorkspaceLinksStream(
                stream, workspace
            );

        case 5:
            return loadWorkspacePageTagsStream(
                stream, workspace
            );

        default:
            return false;
    }
}

boolean loadEncryptedWorkspace(
    const char *folder,
    Workspace *workspace,
    const uint32_t key[4]
) {
    lastB06Error = B06_OK;
    Workspace temp;
    Workspace old;
    char *buffer;
    size_t length;
    FILE *stream;
    boolean valid;
    int i;
    int index;

    if (folder == NULL || workspace == NULL ||
        key == NULL) {
        return b06Fail(B06_INVALID_ARGUMENT);
    }

    if (!workspaceInit(&temp)) {
        return b06Fail(B06_MEMORY_ERROR);
    }

    for (i = 0; i < ENCRYPTED_FILE_COUNT; i++) {
        index = LOAD_ORDER[i];
        buffer = NULL;
        length = 0;

        if (!decryptCSVToMemory(
                folder, index, key,
                &buffer, &length)) {
            workspaceDestroy(&temp);
            return false;
        }

        stream = fmemopen(buffer, length, "r");

        if (stream == NULL) {
            free(buffer);
            workspaceDestroy(&temp);
            return b06Fail(B06_MEMORY_ERROR);
        }

        valid = loadCSVStream(
            index, stream, &temp
        );

        if (fclose(stream) != 0) {
            valid = false;
        }

        free(buffer);

        if (!valid) {
            workspaceDestroy(&temp);
            return b06Fail(B06_CSV_ERROR);
        }
    }

    old = *workspace;
    *workspace = temp;
    workspaceDestroy(&old);
    lastB06Error = B06_OK;
    return true;
}
