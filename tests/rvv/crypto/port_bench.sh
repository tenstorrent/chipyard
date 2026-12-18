#!/bin/bash
# Copy Marian benchmarks into bench/<name>/ (vector asm kernels + scalar refs verbatim; main renamed test_main).
set -e
S=${1:?usage: port_bench.sh <marian sw dir>}
D=$(cd "$(dirname "$0")" && pwd)/bench
mkdir -p $D/shim $D/inc/crypto
cp -r $S/inc/crypto/* $D/inc/crypto/
cp $S/inc/lfsr.h $D/inc/
cp $S/src/common/lfsr.c $S/src/common/benchmarks.c $D/
# no CSR perf reads (cosim-safe)
sed -i -E 's/"rdcycle  %0;"/"li %0, 0;"/; s/"rdinstret  %0;"/"li %0, 0;"/' $D/inc/crypto/share/benchmarks.h
for b in aes:aes_benchmark:test_block_aes_128.c:zvkned.s:aes_dec.c,aes_enc.c \
         sha:sha_benchmark:test_sha.c:zvknh.s:sha256.c,sha512.c \
         sm3:sm3_benchmark:test_sm3.c:zvksh.s:sm3_api.c,sm3_cf256_zksh.c \
         sm4:sm4_benchmark:test_sm4.c:zvksed.s:sm4_reference.c; do
  IFS=: read n d main asm extra <<<"$b"
  mkdir -p $D/$n
  cp $S/src/$d/*.c $S/src/$d/*.s $D/$n/
  python3 - $D/$n/$main <<'PY'
import re,sys
p=sys.argv[1]; s=open(p).read()
PR=re.compile(r'\bprintf\((?:[^;"]|"(?:\\.|[^"\\])*")*\);')
s=re.sub(r'#include\s*[<"](printf\.h|runtime\.h|stdio\.h)[>"]\n','',s)
s='#include "crypto_common.h"\n'+s
s=PR.sub('',s)
s=re.sub(r'\bint\s+main\s*\(\s*(void)?\s*\)','int test_main(void)',s)
open(p,'w').write(s)
PY
done
