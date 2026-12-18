#!/usr/bin/env python3
"""Regenerate the ported tests from Marian sources (strip printf/runtime, resize TEST_VL).
Usage: port_marian.py <marian sw/src dir> ; writes ./<test>/<test>.{c,h}"""
import re, sys, os
src = sys.argv[1]
# test -> (marian dir, c file, h file, new TEST_VL or None)
TESTS = {
 'sm4':  ('basic_sm4',  'basic_sm4.c',  'basic_sm4.h',  None),
 'aes':  ('basic_aes',  'basic_aes.c',  'basic_aes.h',  8),
 'key_expansion': ('key_expansion', 'main.c', 'key_expansion.h', None),
 'sm3':  ('basic_sm3',  'basic_sm3.c',  'basic_sm3.h',  None),
 'gcm':  ('basic_gcm',  'basic_gcm.c',  'basic_gcm.h',  8),
 'sha':  ('basic_sha',  'basic_sha.c',  'basic_sha.h',  None),
 'bit_manip': ('basic_bit_manip', 'basic_bit_manip.c', 'basic_bit_manip.h', 8),
}
PRINTF = re.compile(r'\bprintf\((?:[^;"]|"(?:\\.|[^"\\])*")*\);')
def port(name, d, c, h, vl):
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), name)
    os.makedirs(out, exist_ok=True)
    hs = open(os.path.join(src, d, h)).read()
    cs = open(os.path.join(src, d, c)).read()
    if vl:
        hs = re.sub(r'#define\s+TEST_VL\s+\d+u?', '#define TEST_VL %d' % vl, hs)
    if vl:
        def trim(m):
            items = [x.strip() for x in m.group(2).replace('\n', ' ').split(',') if x.strip()]
            if len(items) <= vl: return m.group(0)
            return m.group(1) + '{\n  ' + ', '.join(items[:vl]) + '\n};'
        hs = re.sub(r'(\[TEST_VL\][^=;]*=\s*)\{([^}]*)\};', trim, hs)
    # header: drop nothing else (golden arrays kept verbatim; excess initialisers truncated by -Wno-excess)
    hs = hs.replace('#include <stdint.h>', '#include <stdint.h>\n#include <stddef.h>', 1) if 'stddef' not in hs else hs
    cs = re.sub(r'#include\s*[<"](riscv_vector\.h|encoding\.h|printf\.h|runtime\.h)[>"]\n', '', cs)
    cs = cs.replace('#include <stdint.h>', '#include "../common/crypto_common.h"\n#include <stdint.h>', 1) \
        if '<stdint.h>' in cs else '#include "../common/crypto_common.h"\n' + cs
    cs = cs.replace('"%s"' % h, '"%s.h"' % name)
    cs = PRINTF.sub('', cs)
    cs = re.sub(r'^[ \t]*print_u(?:32|64)_arr\([^;\n]*\);[ \t]*\n', '', cs, flags=re.M)
    cs = re.sub(r'\bint\s+main\s*\(\s*(void)?\s*\)', 'int test_main(void)', cs)
    # count compare calls, record first failing compare index
    cs = re.sub(r'((?:uint32_t|void)\s+compare_u(?:32|64)_results\([^)]*\)\s*\{)', r'\1\n  g_chk++;', cs)
    cs = cs.replace('fail_count++;', 'fail_count++; if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk;')
    if name == 'aes':  # Whisper v1.809 does not broadcast vs2 EG0 for vaesz.vs when vl>4 (spec-correct golden kept)
        cs = cs.replace('vl = __riscv_vsetvl_e32m1(AVL);', 'vl = __riscv_vsetvl_e32m1(VAESZ_AVL);', 1)
        hs = hs.replace('#define TEST_VL 8', '#define TEST_VL 8\n// vaesz.vs vl: 4 (1 element group) by default; -DVAESZ_MULTI_EG=1 runs vl=8 (spec-correct; fails on Whisper 1.809)\n#ifdef VAESZ_MULTI_EG\n#define VAESZ_AVL TEST_VL\n#else\n#define VAESZ_AVL 4\n#endif', 1)
        open(os.path.join(out, name + '.h'), 'w').write(hs)
    if name == 'key_expansion':  # no compare fn: AES128 check = idx 1, AES256 = idx 2
        cs = cs.replace('// check AES128 results', 'g_chk = 1;').replace('// check AES256 results', 'g_chk = 2;')
    open(os.path.join(out, name + '.c'), 'w').write(
        '// Ported from Marian sw/src/%s/%s (printf/UART/CSR perf stripped; see ../README.md)\n' % (d, c) + cs)
    open(os.path.join(out, name + '.h'), 'w').write(hs)
for n, a in TESTS.items():
    port(n, *a)
