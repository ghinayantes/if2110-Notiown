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

int xteaCTR(
    const uint8_t *input,
    uint8_t *output,
    size_t length,
    const uint32_t key[4],
    uint64_t nonce
) {
    uint64_t counter = nonce;
    uint32_t block[2];
    uint8_t keystream[8];
    size_t offset = 0;
    size_t i;
    size_t blockSize;
    size_t blockCount;

    if (input == NULL || output == NULL || key == NULL) {
        return 0;
    }

    if (length == 0) {
        return 1;
    }

    blockCount = length / 8 + (length % 8 != 0);

    if (blockCount - 1 > UINT64_MAX - nonce) {
        return 0;
    }

    while (offset < length) {
        block[0] = (uint32_t)(counter >> 32);
        block[1] = (uint32_t)counter;

        xteaEncryptBlock(block, key);

        for (i = 0; i < 4; i++) {
            keystream[i] =
                (uint8_t)(block[0] >> (24 - 8 * i));

            keystream[i + 4] =
                (uint8_t)(block[1] >> (24 - 8 * i));
        }

        blockSize = length - offset;

        if (blockSize > 8) {
            blockSize = 8;
        }

        for (i = 0; i < blockSize; i++) {
            output[offset + i] =
                input[offset + i] ^ keystream[i];
        }

        offset += blockSize;
        counter++;
    }
    return 1;
}
