// Hxi2 port-1 branch-flush test: a slow, data-dependent (hard to predict) branch guards a vaesem.vv chain.
// Wrong-path crypto ops must be squashed: v10 only advances on iterations where the branch is architecturally
// taken. A second chain (v12) advances on the other path, so a wrongly-retired / mis-ordered write shows up in either.
#include "../common/crypto_common.h"
#include "aesref.h"

#define N 96
static uint8_t  sa[16] __attribute__((aligned(16))), sb[16] __attribute__((aligned(16)));
static uint8_t  key[16] __attribute__((aligned(16)));
static uint8_t  oa[16] __attribute__((aligned(16))), ob[16] __attribute__((aligned(16)));

static uint32_t cmpb(const uint8_t *a, const uint8_t *b) {
  g_chk++;
  uint32_t f = 0;
  for (int i = 0; i < 16; i++) if (a[i] != b[i]) f++;
  if (f) { if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk; }
  return f;
}

int test_main(void) {
  uint32_t fail = 0;
  aes_init_sbox();
  for (int i = 0; i < 16; i++) { sa[i] = (uint8_t)(i * 11 + 1); sb[i] = (uint8_t)(0xA0 ^ (i * 5)); key[i] = (uint8_t)(i * 31 + 7); oa[i] = sa[i]; ob[i] = sb[i]; }
  init_vrf();
  crypto_vsetvl_e32m1(4);
  asm volatile ("vle32.v v9, (%0)" :: "r"(key) : "memory");
  asm volatile ("vle32.v v10, (%0)" :: "r"(sa) : "memory");
  asm volatile ("vle32.v v12, (%0)" :: "r"(sb) : "memory");
  uint64_t x = 0x1234567;
  for (int it = 0; it < N; it++) {
    // xorshift + a division chain so the branch resolves late and the predictor sees noise
    x ^= x << 13; x ^= x >> 7; x ^= x << 17;
    volatile uint64_t d = (x | 0xFFFF) / ((x & 0xFF) | 3);
    uint64_t c = (d ^ (d >> 5) ^ (x >> 11)) & 1;
    if (c) {
      asm volatile ("vaesem.vv v10, v9");
      asm volatile ("vaesem.vv v10, v9");
      aes_em_round(oa, key); aes_em_round(oa, key);
    } else {
      asm volatile ("vaesem.vv v12, v9");
      aes_em_round(ob, key);
    }
  }
  asm volatile ("vse32.v v10, (%0)" :: "r"(sa) : "memory");
  asm volatile ("vse32.v v12, (%0)" :: "r"(sb) : "memory");
  fail += cmpb(sa, oa);
  fail += cmpb(sb, ob);
  return fail != 0;
}
