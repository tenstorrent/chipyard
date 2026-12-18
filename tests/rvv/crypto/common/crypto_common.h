// Shared bare-metal support for the ported Marian crypto tests (Caracal/Hxi2).
// Replaces printf/runtime.h/encoding.h/riscv_vector.h. main() lives here and
// calls test_main(); pass => tohost=1, fail => (first failing check idx<<1)|1.
#ifndef CRYPTO_COMMON_H
#define CRYPTO_COMMON_H
#include <stdint.h>
#include <stddef.h>

extern volatile uint64_t tohost;

static uint32_t g_chk = 0;        // index of the current compare call (1-based)
static uint32_t g_first_fail = 0; // first failing compare index
static uint64_t g_fail_mask = 0;  // bit idx set for every failing compare index

// No cycle/instret reads: perf counters are dropped (cosim-safe, deterministic).
#define read_csr(r) ((uint64_t)0)

static inline uint64_t crypto_vsetvl_e8m1(uint64_t avl) {
  uint64_t vl; asm volatile ("vsetvli %0, %1, e8, m1, ta, ma" : "=r"(vl) : "r"(avl)); return vl;
}
static inline uint64_t crypto_vsetvl_e32m1(uint64_t avl) {
  uint64_t vl; asm volatile ("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl)); return vl;
}
static inline uint64_t crypto_vsetvl_e64m1(uint64_t avl) {
  uint64_t vl; asm volatile ("vsetvli %0, %1, e64, m1, ta, ma" : "=r"(vl) : "r"(avl)); return vl;
}
#define __riscv_vsetvl_e8m1  crypto_vsetvl_e8m1
#define __riscv_vsetvl_e32m1 crypto_vsetvl_e32m1
#define __riscv_vsetvl_e64m1 crypto_vsetvl_e64m1

static inline void init_vrf(void) {
  uint64_t vl = crypto_vsetvl_e8m1(64);
  (void)vl;
  asm volatile (
    "vmv.v.i v0,0\n vmv.v.i v1,0\n vmv.v.i v2,0\n vmv.v.i v3,0\n"
    "vmv.v.i v4,0\n vmv.v.i v5,0\n vmv.v.i v6,0\n vmv.v.i v7,0\n"
    "vmv.v.i v8,0\n vmv.v.i v9,0\n vmv.v.i v10,0\n vmv.v.i v11,0\n"
    "vmv.v.i v12,0\n vmv.v.i v13,0\n vmv.v.i v14,0\n vmv.v.i v15,0\n"
    "vmv.v.i v16,0\n vmv.v.i v17,0\n vmv.v.i v18,0\n vmv.v.i v19,0\n"
    "vmv.v.i v20,0\n vmv.v.i v21,0\n vmv.v.i v22,0\n vmv.v.i v23,0\n"
    "vmv.v.i v24,0\n vmv.v.i v25,0\n vmv.v.i v26,0\n vmv.v.i v27,0\n"
    "vmv.v.i v28,0\n vmv.v.i v29,0\n vmv.v.i v30,0\n vmv.v.i v31,0\n" ::: "memory");
}

int test_main(void);

int main(void) {
  int r = test_main();
  uint64_t code = 1;
  // fail: bits[7:1]=first failing check idx, bit0=1, bits[63:16]=mask of all failing idx
  if (r) code = (g_fail_mask << 16) | ((uint64_t)(g_first_fail ? g_first_fail : 0x7e) << 1) | 1;
  tohost = code;
  for (;;) {}
}
#endif
