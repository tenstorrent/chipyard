#!/bin/bash
# Run ported crypto ELFs on the Hxi2 debug simv with Whisper cosim, ONE AT A TIME (shared whisper_connect socket).
# Usage: run_rtl.sh [-c container] <elf basename>...   e.g. run_rtl.sh sm4 aes key_expansion hxi2_mixed
# Env: CONFIG (default MegaBoomV4VectorWideHxi2Config), EXTRA (extra sim flags, e.g. "+verbose")
# Pass = "*** PASSED ***". Logs: sims/vcs/crypto_logs/<elf>.log (make output incl. cosim lines).
CT=silly_bell
[ "$1" = "-c" ] && { CT=$2; shift 2; }
CONFIG=${CONFIG:-MegaBoomV4VectorWideHxi2Config}
for t in "$@"; do
  podman exec "$CT" bash -c "
    source /opt/conda/etc/profile.d/conda.sh; cd /root/my-chipyard && source env.sh >/dev/null 2>&1
    cd sims/vcs && mkdir -p crypto_logs && rm -f whisper_connect
    USE_IMAGE_WHISPER=1 DUMP_BINARY=0 timeout 1800 make CONFIG=$CONFIG \
      WHISPER_JSON=/root/my-chipyard/sims/cosim/bridge/whisper/config/boom_hxi2.json \
      EXTRA_SIM_FLAGS='$EXTRA' run-binary-debug-hex \
      BINARY=/root/my-chipyard/tests/rvv/crypto/elf/$t.elf > crypto_logs/$t.log 2>&1
    rm -f whisper_connect
    cat output/chipyard.harness.TestHarness.$CONFIG/$t.out >> crypto_logs/$t.log 2>/dev/null
    if grep -q '\*\*\* PASSED \*\*\*' crypto_logs/$t.log; then r=PASS
    elif grep -q 'MISMATCH\|Mismatch' crypto_logs/$t.log; then r='FAIL(cosim mismatch)'
    elif grep -q 'Pipeline has hung' crypto_logs/$t.log; then r='FAIL(hang)'
    elif grep -q 'FAILED' crypto_logs/$t.log; then r='FAIL('\$(grep -o 'FAILED.*' crypto_logs/$t.log | head -1)')'
    else r='FAIL(unknown)'; fi
    printf '%-24s %s\n' $t \"\$r\""
done
