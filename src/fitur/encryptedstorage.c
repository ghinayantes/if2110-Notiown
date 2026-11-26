#define _GNU_SOURCE

#include "fitur/header/encryptedstorage.h"
#include "fitur/header/save.h"
#include "fitur/header/encryption.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdint.h>

#define ENCRYPTED_FILE_COUNT 6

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

/* Checksum sederhana untuk mendeteksi kesalahan dekripsi.
   Ini bukan autentikasi kriptografis. */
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

boolean saveEncryptedWorkspace(
    const char *folder,
    const Workspace *workspace,
    const uint32_t key[4]
) {
    char filename[1024];
    struct stat info;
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
        return false;
    }

    if (mkdir(folder, 0700) != 0) {
        if (errno != EEXIST ||
            stat(folder, &info) != 0 ||
            !S_ISDIR(info.st_mode)) {
            return false;
        }
    }

    for (i = 0; i < ENCRYPTED_FILE_COUNT; i++) {
        plain = NULL;
        cipher = NULL;
        length = 0;

        if (!serializeCSVToMemory(workspace, i, &plain, &length)) {
            return false;
        }

        cipher = malloc(length == 0 ? 1 : length);
        if (cipher == NULL) {
            free(plain);
            return false;
        }

        if (!generateNonce(&nonce)) {
            free(cipher);
            free(plain);
            return false;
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
            return false;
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
            return false;
        }

        file = fopen(filename, "wb");
        if (file == NULL) {
            free(cipher);
            free(plain);
            return false;
        }

        /* Format: magic(4), nonce(8), checksum(4), ciphertext. */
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
            return false;
        }
    }

    return true;
}
