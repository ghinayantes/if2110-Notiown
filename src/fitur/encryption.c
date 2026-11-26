#include "fitur/header/encryption.h"

void xteaEncryptBlock(uint32_t data[2], const uint32_t key[4]) {
    uint32_t v0 = data[0];
    uint32_t v1 = data[1];
    uint32_t sum = 0;

    const uint32_t delta = UINT32_C(0x9E3779B9);
    int i;

    for (i = 0; i < XTEA_ROUNDS; i++) {
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1)
              ^ (sum + key[sum & 3]);

        sum += delta;

        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0)
              ^ (sum + key[(sum >> 11) & 3]);
    }

    data[0] = v0;
    data[1] = v1;
}
