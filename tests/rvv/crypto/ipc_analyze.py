#!/usr/bin/env python3
"""Crypto-port IPC from a filtered trace (run_ipc.sh). Usage: ipc_analyze.py <trace.txt[.gz]> [eg_per_op]"""
import re, sys, gzip, collections
p = sys.argv[1]
eg_per_op = float(sys.argv[2]) if len(sys.argv) > 2 else 2.0
op = gzip.open(p, 'rt', errors='replace') if p.endswith('.gz') else open(p, errors='replace')
RET = re.compile(r'<(\d+)> Whisper Step #(\d+): \[Hart=0, InstrTag=0x0, ChangeCount=\d+, PC=0x([0-9a-f]+), Opcode=0x[0-9a-f]+,\s+(\S+)')
CRY = re.compile(r'^(vaes|vsha2|vsm3|vsm4|vgh|vgmul)')
TAG = re.compile(r'VecCiiTagTable (src|wb) rob=\s*(\d+) tag=\s*(\d+)')
rets = []            # (cycle, mnemonic)
clk_lines = 0
tag_ev = []          # (clk_lines_at_event, kind, tag)
for l in op:
    m = RET.search(l)
    if m:
        rets.append((int(m.group(1)), m.group(4))); continue
    if 'VecBusyTable read' in l:
        clk_lines += 1; continue
    m = TAG.search(l)
    if m:
        tag_ev.append((clk_lines, m.group(1), int(m.group(3))))
tot = len(rets)
cry = [c for c, mn in rets if CRY.match(mn)]
print('retired instrs total:', tot, ' last retire cycle:', rets[-1][0] if rets else None)
print('crypto instrs retired:', len(cry))
if not cry:
    sys.exit(0)
first, last = cry[0], cry[-1]
win = last - first + 1
mix = collections.Counter(mn for c, mn in rets if CRY.match(mn))
print('mix:', dict(mix))
print('window cycles (first..last crypto retire): %d  [%d..%d]' % (win, first, last))
print('crypto IPC (instrs/window): %.4f' % (len(cry) / win))
eg = len(cry) * eg_per_op
print('EG beats (assumed %.1f EG/op): %d  -> EG/cycle %.4f  (peak 0.5 = 2 cyc/EG)' % (eg_per_op, eg, eg / win))
core = sum(1 for c, mn in rets if first <= c <= last)
print('core IPC over window: %.3f  (%d instrs)' % (core / win, core))
busy = min(1.0, eg * 2 / win)
print('port occupancy (2 cyc/EG): %.1f%%   idle: %.1f%%' % (busy * 100, (1 - busy) * 100))
cyc_with = len(set(cry))
print('cycles in window with a crypto retire: %d (%.1f%%)' % (cyc_with, 100.0 * cyc_with / win))
# tags in flight vs derived clock (8 VecBusyTable read lines per cycle)
if tag_ev:
    inflight = set(); occ = []
    last_t = None
    hist = collections.Counter()
    prev_c = tag_ev[0][0] // 8
    for lines, kind, tag in tag_ev:
        c = lines // 8
        if c != prev_c:
            hist[len(inflight)] += (c - prev_c)
            prev_c = c
        if kind == 'src': inflight.add(tag)
        else: inflight.discard(tag)
    tot_c = sum(hist.values())
    print('derived clock total cycles: %d (clock lines %d)' % (clk_lines // 8, clk_lines))
    print('tags in flight histogram (cycles with N tags, over %d tag-active cycles; approx: src adds, wb frees):' % tot_c)
    for k in sorted(hist):
        print('  %2d: %6d (%.1f%%)' % (k, hist[k], 100.0 * hist[k] / max(1, tot_c)))
    print('max in flight:', max(hist) if hist else 0)
