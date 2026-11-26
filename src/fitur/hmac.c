#include "fitur/header/hmac.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define HMAC_BLOCK_SIZE 64

int hmacSHA256(
    const uint8_t *key,
    size_t keyLength,
    const uint8_t *data,
    size_t dataLength,
    uint8_t result[SHA256_DIGEST_SIZE]
) {
    uint8_t keyBlock[HMAC_BLOCK_SIZE] = {0};
    uint8_t innerPad[HMAC_BLOCK_SIZE];
    uint8_t outerPad[HMAC_BLOCK_SIZE];
    uint8_t innerHash[SHA256_DIGEST_SIZE];
    uint8_t outerInput[HMAC_BLOCK_SIZE + SHA256_DIGEST_SIZE];
    uint8_t *innerInput;
    size_t i;

    if (result == NULL ||
        (key == NULL && keyLength > 0) ||
        (data == NULL && dataLength > 0)) {
        return 0;
    }

    if (keyLength > HMAC_BLOCK_SIZE) {
        sha256(key, keyLength, keyBlock);
    } else if (keyLength > 0) {
        memcpy(keyBlock, key, keyLength);
    }

    for (i = 0; i < HMAC_BLOCK_SIZE; i++) {
        innerPad[i] = keyBlock[i] ^ 0x36;
        outerPad[i] = keyBlock[i] ^ 0x5c;
    }

    if (dataLength > SIZE_MAX - HMAC_BLOCK_SIZE) {
        return 0;
    }

    innerInput = malloc(HMAC_BLOCK_SIZE + dataLength);

    if (innerInput == NULL) {
        return 0;
    }

    memcpy(innerInput, innerPad, HMAC_BLOCK_SIZE);

    if (dataLength > 0) {
        memcpy(innerInput + HMAC_BLOCK_SIZE, data, dataLength);
    }

    sha256(
        innerInput,
        HMAC_BLOCK_SIZE + dataLength,
        innerHash
    );

    free(innerInput);

    memcpy(outerInput, outerPad, HMAC_BLOCK_SIZE);

    memcpy(
        outerInput + HMAC_BLOCK_SIZE,
        innerHash,
        SHA256_DIGEST_SIZE
    );

    sha256(
        outerInput,
        sizeof(outerInput),
        result
    );

    return 1;
}
