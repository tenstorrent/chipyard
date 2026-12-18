#!/bin/bash
# Hxi2 crypto IPC runs: +verbose +vecTrace=1, output filtered in-pipe to a compact trace (no multi-GB logs).
# Usage: run_ipc.sh <elf basename>... ; output: sims/vcs/crypto_logs/ipc/<elf>/trace.txt (gzip after analysis)
CT=silly_bell
CONFIG=${CONFIG:-MegaBoomV4VectorWideHxi2Config}
for t in "$@"; do
  podman exec "$CT" bash -c "
    source /opt/conda/etc/profile.d/conda.sh; cd /root/my-chipyard && source env.sh >/dev/null 2>&1
    cd sims/vcs && mkdir -p crypto_logs/ipc/$t && rm -f whisper_connect
    USE_IMAGE_WHISPER=1 DUMP_BINARY=0 timeout 3000 make CONFIG=$CONFIG \
      WHISPER_JSON=/root/my-chipyard/sims/cosim/bridge/whisper/config/boom_hxi2.json \
      EXTRA_SIM_FLAGS='+verbose +vecTrace=1' run-binary-debug-hex \
      BINARY=/root/my-chipyard/tests/rvv/crypto/elf/$t.elf 2>&1 | grep -aE 'Whisper Step #[0-9]+: \[Hart=0, InstrTag=0x0, ChangeCount=|VecBusyTable read rob=[0-9]+ pvl_busy|VecCiiTagTable (src|wb)|PASSED|hung|FAILED|ismatch' > crypto_logs/ipc/$t/trace.txt
    rm -f whisper_connect
    cat output/chipyard.harness.TestHarness.$CONFIG/$t.out >> crypto_logs/ipc/$t/trace.txt 2>/dev/null"
  printf '%-16s %s lines, %s\n' $t "$(wc -l < ../../../sims/vcs/crypto_logs/ipc/$t/trace.txt)" "$(grep -ac 'PASSED' ../../../sims/vcs/crypto_logs/ipc/$t/trace.txt | sed 's/1/PASS/;s/0/NOPASS/')"
done
