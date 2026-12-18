#!/usr/bin/env python3
"""Per-op cycles/instret for bench_aes_perf from marker hints in the cosim retire trace.
Markers (slti x0,x0,imm): 0x101 = test_rdinstret, 0x102 = test_rdcycle. A region starts after the cycle marker
that follows the start instret marker and ends at the next instret marker. Usage: perf_regions.py trace.txt[.gz] [iters]"""
import re, sys, gzip, statistics
p = sys.argv[1]; iters = int(sys.argv[2]) if len(sys.argv) > 2 else 4
op = gzip.open(p, 'rt', errors='replace') if p.endswith('.gz') else open(p, errors='replace')
R = re.compile(r'<(\d+)> Whisper Step #(\d+): \[Hart=0, InstrTag=0x0, ChangeCount=\d+, PC=0x[0-9a-f]+, Opcode=0x[0-9a-f]+,\s+slti\s+x0,\s*x0,\s*(\S+?)\]?\s*$')
marks = []
for l in op:
    m = R.search(l)
    if m:
        imm = int(m.group(3), 0)
        if imm in (0x101, 0x102):
            marks.append((imm, int(m.group(1)), int(m.group(2))))
# marks come as I,C (start) ... I,C (end) per region -> 4 marks per region
regs = []
for i in range(0, len(marks) - 3, 4):
    (a, b, c, d) = marks[i:i + 4]
    assert a[0] == 0x101 and b[0] == 0x102 and c[0] == 0x101 and d[0] == 0x102, (i, marks[i:i + 4])
    regs.append((c[1] - b[1], c[2] - b[2] - 1))   # cycles, instrs strictly between start-cycle marker and end-instret marker
names = []
for fn in ['scalar128', 'vector128', 'scalar256', 'vector256']:
    for it in range(iters):
        for o in ['kse', 'enc', 'ksd', 'dec']:
            names.append((fn, o, it))
print('regions found: %d (expected %d)' % (len(regs), len(names)))
res = {}
for (fn, o, it), (c, n) in zip(names, regs):
    res.setdefault((fn, o), []).append((c, n))
print('%-10s %-4s %-28s %-28s %s' % ('variant', 'op', 'cycles per iter', 'instret per iter', 'steady(last) cyc/instr/IPC'))
for (fn, o), v in res.items():
    cs = [x[0] for x in v]; ns = [x[1] for x in v]
    print('%-10s %-4s %-28s %-28s %d / %d / %.2f   mean(it>=2) cyc %.0f' % (fn, o, cs, ns, cs[-1], ns[-1], ns[-1] / cs[-1] if cs[-1] else 0, statistics.mean(cs[1:]) if len(cs) > 1 else cs[0]))
