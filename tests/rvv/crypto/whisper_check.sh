#!/bin/bash
# Run every ELF on Whisper alone (inside the persistent podman container). Pass = "write to to-host: 1".
# Usage (host): tests/rvv/crypto/whisper_check.sh [container=silly_bell] ; set CFG=... to pick a config.
CT=${1:-silly_bell}
CFG=${CFG:-sims/cosim/bridge/whisper/config/boom_hxi2.json}
cd "$(dirname "$0")/../../.."
for e in tests/rvv/crypto/elf/*.elf; do
  printf '%-28s ' "$(basename $e)"
  podman exec "$CT" bash -c "cd /root/my-chipyard && timeout 60 /chipyard/sims/whisper/build-Linux/whisper --configfile $CFG $e 2>&1 | grep -i 'stop'"
done
