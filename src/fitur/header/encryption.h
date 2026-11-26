#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <stdint.h>

#define XTEA_ROUNDS 32

/* Mengenkripsi satu blok yang terdiri dari dua uint32_t.
   data diubah secara langsung. */
void xteaEncryptBlock(uint32_t data[2], const uint32_t key[4]);

#endif
