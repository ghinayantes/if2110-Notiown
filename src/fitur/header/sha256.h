#ifndef SHA256_H
#define SHA256_H

#include <stddef.h>
#include <stdint.h>

#define SHA256_DIGEST_SIZE 32

/* Menghitung SHA-256 dari data sepanjang length byte.
   Hasilnya ditulis ke digest (32 byte).
   Tidak mengubah data masukan. */
void sha256(
    const uint8_t *data,
    size_t length,
    uint8_t digest[SHA256_DIGEST_SIZE]
);

#endif
