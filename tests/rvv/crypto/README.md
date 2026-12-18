# Crypto test ports (Marian -> Caracal / Hxi2)

Bare-metal ELFs (crt zeroes GPRs+fcsr, enables mstatus.VS/FS, `tohost` in DRAM). Pass = `tohost==1`;
fail = `(mask<<16) | (first_failing_check<<1) | 1`, trap = `0x1F`. No printf/UART/CSR perf reads.
VLEN=256: e32m1 vl=8 (e64m1 vl=4); all Zvk ops use vl multiple of 4 (EGS), vstart=0.
Goldens are Marian's static arrays (SM4 standard vector, FIPS-197 style AES, etc.), kept verbatim; the 12-element
tests (aes, gcm, bit_manip) were truncated to the first 8 elements (all ops are per element-group independent;
`.vs` forms broadcast vs2 EG0). Every golden was independently confirmed by Whisper v1.809 (Zvk executed) = 7/7 + 3/4 benches.

Build: `./build_all.sh [outdir]` (host gcc 13.2, `-march=rv64gcv_zvkned_zvknha_zvknhb_zvksh_zvksed_zvkg_zvbb_zvbc`; default `./elf`).
Regenerate sources from Marian: `port_marian.py <Marian/sw/src>`, `port_bench.sh <Marian/sw>`.
Whisper-only check: `./whisper_check.sh` (uses `boom_hxi2.json`).

| ELF | Ops | vl / LMUL | Golden source | Whisper 1.809 | RTL expectation |
|---|---|---|---|---|---|
| sm4 | vsm4k.vi, vsm4r.vv, vsm4r.vs | e32m1 vl=4 | SM4 standard test vector | PASS | pass |
| aes | vaesz.vs, vaesem/ef/dm/df .vs+.vv | e32m1 vl=8 (vaesz.vs vl=4) | Marian refs | PASS | pass |
| aes_vaesz_multi | same, vaesz.vs at vl=8 | e32m1 vl=8 | Marian refs (spec-correct: vs2 EG0 broadcast) | FAIL (mask 0x2): Whisper does not broadcast vs2 EG0 for vaesz.vs on EG>0 | pass (spec); cosim does not compare port-1 writes |
| key_expansion | vaeskf1.vi x10 (AES128), vaeskf2.vi (AES256) | e32m1 vl=4 | Marian round-key arrays | PASS | pass |
| sm3 | vsm3c.vi, vsm3me.vv | e32m1 vl=8 | Marian refs (Spike-derived) | PASS | pass |
| gcm | vghsh.vv, vgmul.vv | e32m1 vl=8 | Marian refs | PASS | pass |
| sha | vsha2ms/ch/cl.vv SEW32 and SEW64 | e32m1 vl=8, e64m1 vl=4 | Marian refs | PASS (needs zvknhb in ISA) | pass |
| bit_manip | vandn, vbrev8, vrev8, vrol/vror .vv/.vx/.vi | e32m1 vl=8 | Marian refs | PASS | **SKIP in P5 (Zvbb not enabled until M2)**: expect illegal-instruction trap -> tohost 0x1F |
| bench_aes | AES128/256 ECB vector kernels (vaeskf1/2, vaesz/em/ef/dm/df) vs scalar C | VLEN-agnostic asm | scalar reference in same ELF (pt==dec(enc(pt))) | PASS | pass |
| bench_sha | SHA-256/512 vector (Zvknh) vs scalar | e32/e64 | scalar ref | PASS | pass |
| bench_sm3 | SM3 vector (vsm3me/vsm3c) vs scalar | e32 | scalar ref | **TRAP** at `vsm3me.vv v12,v16,v12` (vd==vs1): Whisper v1.809 rejects as illegal | pass if Hxi2 accepts vd==vs1 (crypto-hxi.rst T7); not Whisper-validated |
| bench_sm4 | SM4 vector (vsm4k/vsm4r) vs scalar | e32 | scalar ref | PASS | pass |

Notes
- Whisper ISA: give `zvknhb` only. With both `zvknha_zvknhb` in the string, Whisper treats SHA as zvknha (SEW32 only) and
  vsha2* trap. `sims/cosim/bridge/whisper/config/boom_hxi2.json` does this.
- Benchmark sources keep Marian's vendor kernels (`bench/*/zvk*.s`, Rivos Apache-2.0) and C refs verbatim; perf counters read as 0.

## Hxi2 directed stress tests (new, `hxi2/`, `make OUT=elf hxi2`)
| ELF | Purpose | Golden | Whisper |
|---|---|---|---|
| hxi2_mixed | 24 iterations interleaving port-0 vadd/vmul/vxor/vse32 with two vaesem.vv chains (one with vd as source), arbitration stress | scalar vector model + software AES round (`hxi2/aesref.h`) | PASS |
| hxi2_flush | slow, data-dependent branch (div chain, xorshift) guarding vaesem.vv chains; wrong-path crypto must be squashed (96 iterations, two chains on opposite paths) | software AES round | PASS |

RTL run: `./run_rtl.sh sm4 aes key_expansion sm3 gcm sha gcm hxi2_mixed hxi2_flush ...` (one at a time; logs in `sims/vcs/crypto_logs/`).
