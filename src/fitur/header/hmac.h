#ifndef HMAC_H
#define HMAC_H

#include <stddef.h>
#include <stdint.h>

#include "fitur/header/sha256.h"

/* Menghasilkan HMAC-SHA256 sepanjang 32 byte.
   Return 1 jika berhasil, 0 jika gagal. */
int hmacSHA256(
    const uint8_t *key,
    size_t keyLength,
    const uint8_t *data,
    size_t dataLength,
    uint8_t result[SHA256_DIGEST_SIZE]
);

#endif
