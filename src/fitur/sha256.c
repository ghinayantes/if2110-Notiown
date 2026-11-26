#include "fitur/header/sha256.h"

#include <string.h>

static const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

static uint32_t rotateRight(uint32_t x, unsigned int n) {
    return (x >> n) | (x << (32 - n));
}

static uint32_t readBE32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) |
           ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) |
           (uint32_t)p[3];
}

static void writeBE32(uint8_t *p, uint32_t x) {
    p[0] = (uint8_t)(x >> 24);
    p[1] = (uint8_t)(x >> 16);
    p[2] = (uint8_t)(x >> 8);
    p[3] = (uint8_t)x;
}

static void processBlock(uint32_t state[8], const uint8_t block[64]) {
    uint32_t w[64];
    uint32_t a, b, c, d, e, f, g, h;
    uint32_t s0, s1, ch, maj, t1, t2;
    int i;

    for (i = 0; i < 16; i++) {
        w[i] = readBE32(block + 4 * i);
    }

    for (i = 16; i < 64; i++) {
        s0 = rotateRight(w[i - 15], 7) ^
             rotateRight(w[i - 15], 18) ^
             (w[i - 15] >> 3);

        s1 = rotateRight(w[i - 2], 17) ^
             rotateRight(w[i - 2], 19) ^
             (w[i - 2] >> 10);

        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }

    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    f = state[5];
    g = state[6];
    h = state[7];

    for (i = 0; i < 64; i++) {
        s1 = rotateRight(e, 6) ^
             rotateRight(e, 11) ^
             rotateRight(e, 25);

        ch = (e & f) ^ (~e & g);

        t1 = h + s1 + ch + K[i] + w[i];

        s0 = rotateRight(a, 2) ^
             rotateRight(a, 13) ^
             rotateRight(a, 22);

        maj = (a & b) ^ (a & c) ^ (b & c);

        t2 = s0 + maj;

        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

void sha256(
    const uint8_t *data,
    size_t length,
    uint8_t digest[SHA256_DIGEST_SIZE]
) {
    uint32_t state[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    uint8_t tail[128] = {0};
    uint64_t bitLength = (uint64_t)length * 8;
    size_t offset = 0;
    size_t remaining;
    size_t paddedLength;
    int i;

    if (digest == NULL || (data == NULL && length != 0)) {
        return;
    }

    while (length - offset >= 64) {
        processBlock(state, data + offset);
        offset += 64;
    }

    remaining = length - offset;

    if (remaining > 0) {
        memcpy(tail, data + offset, remaining);
    }

    tail[remaining] = 0x80;

    paddedLength = (remaining < 56) ? 64 : 128;

    for (i = 0; i < 8; i++) {
        tail[paddedLength - 1 - i] =
            (uint8_t)(bitLength >> (8 * i));
    }

    processBlock(state, tail);

    if (paddedLength == 128) {
        processBlock(state, tail + 64);
    }

    for (i = 0; i < 8; i++) {
        writeBE32(digest + 4 * i, state[i]);
    }
}
