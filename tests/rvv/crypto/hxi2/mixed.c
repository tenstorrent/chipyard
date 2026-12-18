// Hxi2 mixed vector + crypto stress: interleaves port-0 vector ALU/mul/load/store with port-1 vaesem.vv
// chains on disjoint registers (and a vd-source chain v8 -> v8), checks both against scalar models.
#include "../common/crypto_common.h"
#include "aesref.h"

#define N 24
static uint32_t va[8] __attribute__((aligned(32))), vb[8] __attribute__((aligned(32)));
static uint32_t vsum[8] __attribute__((aligned(32))), vprod[8] __attribute__((aligned(32)));
static uint8_t  st0[16] __attribute__((aligned(16))), st1[16] __attribute__((aligned(16)));
static uint8_t  key[16] __attribute__((aligned(16)));
static uint8_t  ost0[16] __attribute__((aligned(16))), ost1[16] __attribute__((aligned(16)));
static uint32_t chk_sum[8], chk_prod[8];

static uint32_t cmp8(const uint32_t *a, const uint32_t *b, int n) {
  g_chk++;
  uint32_t f = 0;
  for (int i = 0; i < n; i++) if (a[i] != b[i]) f++;
  if (f) { if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk; }
  return f;
}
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
  for (int i = 0; i < 8; i++) { va[i] = 0x9e3779b9u * (i + 1); vb[i] = 0x85ebca6bu ^ (i * 0x01010101u); }
  for (int i = 0; i < 16; i++) { st0[i] = (uint8_t)(i * 17 + 3); st1[i] = (uint8_t)(255 - i * 7); key[i] = (uint8_t)(i * 29 + 5); }
  for (int i = 0; i < 16; i++) { ost0[i] = st0[i]; ost1[i] = st1[i]; }
  init_vrf();
  crypto_vsetvl_e32m1(8);
  asm volatile ("vle32.v v1, (%0)" :: "r"(va) : "memory");
  asm volatile ("vle32.v v2, (%0)" :: "r"(vb) : "memory");
  asm volatile ("vle32.v v9, (%0)" :: "r"(key) : "memory");   // round key (EG0)
  asm volatile ("vle32.v v8, (%0)" :: "r"(st0) : "memory");   // chain A (vd is also a source)
  asm volatile ("vle32.v v10, (%0)" :: "r"(st1) : "memory");  // chain B
  for (int i = 0; i < 8; i++) { chk_sum[i] = 0; chk_prod[i] = 1; }
  for (int it = 0; it < N; it++) {
    // port-0 vector and port-1 crypto ops interleaved back to back, independent registers
    asm volatile ("vadd.vv v3, v1, v2");
    asm volatile ("vaesem.vv v8, v9");
    asm volatile ("vmul.vv v4, v1, v2");
    asm volatile ("vaesem.vv v10, v9");
    asm volatile ("vadd.vv v5, v3, v4");
    asm volatile ("vaesem.vv v8, v9");
    asm volatile ("vxor.vv v1, v1, v3");
    asm volatile ("vse32.v v5, (%0)" :: "r"(vsum) : "memory");   // port-0 store in flight with crypto
    asm volatile ("vaesem.vv v10, v9");
    // scalar model
    uint32_t s1[8], s3[8], s4[8], s5[8];
    for (int i = 0; i < 8; i++) { s1[i] = 0; }
    aes_em_round(ost0, key); aes_em_round(ost1, key);
    aes_em_round(ost0, key); aes_em_round(ost1, key);
    // vector scalar-model uses current va snapshot tracked in chk_* arrays
    for (int i = 0; i < 8; i++) {
      s3[i] = va[i] + vb[i]; s4[i] = va[i] * vb[i]; s5[i] = s3[i] + s4[i];
      chk_sum[i] = s5[i];
      va[i] ^= s3[i];                       // mirrors vxor.vv v1,v1,v3
    }
    (void)s1;
    fail += cmp8(vsum, chk_sum, 8);
  }
  asm volatile ("vse32.v v8, (%0)" :: "r"(st0) : "memory");
  asm volatile ("vse32.v v10, (%0)" :: "r"(st1) : "memory");
  fail += cmpb(st0, ost0);
  fail += cmpb(st1, ost1);
  (void)chk_prod; (void)vprod;
  return fail != 0;
}
