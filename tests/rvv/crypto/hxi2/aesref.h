// Tiny software AES single-round model (vaesem.vv semantics) used as golden by the Hxi2 stress tests.
// Block bytes are in memory order (EG little-endian); state[4*c+r] = row r, column c.
#ifndef AESREF_H
#define AESREF_H
#include <stdint.h>

static uint8_t aes_sbox[256];

static inline uint8_t aes_xt(uint8_t x) { return (uint8_t)((x << 1) ^ ((x >> 7) * 0x1b)); }

static void aes_init_sbox(void) {
  // generate S-box: multiplicative inverse in GF(2^8) + affine transform
  uint8_t p = 1, q = 1;
  do {
    p = p ^ (uint8_t)(p << 1) ^ ((p & 0x80) ? 0x1b : 0);          // p *= 3
    q ^= q << 1; q ^= q << 2; q ^= q << 4; if (q & 0x80) q ^= 0x09; // q /= 3
    uint8_t x = q ^ (uint8_t)((q << 1) | (q >> 7)) ^ (uint8_t)((q << 2) | (q >> 6)) ^
                (uint8_t)((q << 3) | (q >> 5)) ^ (uint8_t)((q << 4) | (q >> 4));
    aes_sbox[p] = x ^ 0x63;
  } while (p != 1);
  aes_sbox[0] = 0x63;
}

// one middle encryption round: SubBytes, ShiftRows, MixColumns, AddRoundKey
static void aes_em_round(uint8_t *s, const uint8_t *k) {
  uint8_t t[16], u[16];
  for (int i = 0; i < 16; i++) t[i] = aes_sbox[s[i]];
  for (int c = 0; c < 4; c++)
    for (int r = 0; r < 4; r++) u[4 * c + r] = t[4 * ((c + r) & 3) + r];
  for (int c = 0; c < 4; c++) {
    uint8_t *a = &u[4 * c];
    uint8_t a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    s[4 * c + 0] = aes_xt(a0) ^ (aes_xt(a1) ^ a1) ^ a2 ^ a3 ^ k[4 * c + 0];
    s[4 * c + 1] = a0 ^ aes_xt(a1) ^ (aes_xt(a2) ^ a2) ^ a3 ^ k[4 * c + 1];
    s[4 * c + 2] = a0 ^ a1 ^ aes_xt(a2) ^ (aes_xt(a3) ^ a3) ^ k[4 * c + 2];
    s[4 * c + 3] = (aes_xt(a0) ^ a0) ^ a1 ^ a2 ^ aes_xt(a3) ^ k[4 * c + 3];
  }
}
#endif
