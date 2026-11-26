#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <stdint.h>
#include <stddef.h>

#define XTEA_ROUNDS 32

/* Mengenkripsi satu blok yang terdiri dari dua uint32_t.
   data diubah secara langsung. */
void xteaEncryptBlock(uint32_t data[2], const uint32_t key[4]);

/* Mengenkripsi atau mendekripsi data menggunakan XTEA-CTR.
   input dan output boleh menunjuk buffer yang sama.
   nonce harus unik untuk setiap enkripsi dengan kunci yang sama.
   Fungsi ini belum menyediakan autentikasi data. */
void xteaCTR(
    const uint8_t *input,
    uint8_t *output,
    size_t length,
    const uint32_t key[4],
    uint64_t nonce
);

#endif
