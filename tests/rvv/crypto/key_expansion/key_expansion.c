// Ported from Marian sw/src/key_expansion/main.c (printf/UART/CSR perf stripped; see ../README.md)
#include "../common/crypto_common.h"
/*
 * File      : key_expansion.c
 * Test      : key_expansion
 * Author(s) : Tom Szymkowiak <thomas.szymkowiak@tuni.fi>
 * Date      : 31-jan-2024
 * Description: Test to exercise the AES Key Expansion instructions
 *              i.e. vaeskf1.vi, vaeskf2.vi
 */


#include "key_expansion.h"

int test_main(void) {

  // performance counters
  uint64_t aes128_cycle_count_start, aes128_cycle_count_end,
           aes256_cycle_count_start, aes256_cycle_count_end;
  uint64_t aes128_insnret_start, aes128_insnret_end,
           aes256_insnret_start, aes256_insnret_end;
  
  uint32_t fail_count = 0;

  uint64_t AVL = 4;  
  uint64_t vl  = 0;
  
    

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  

  asm volatile ("vle32.v v1, (%0);" :: "r"(aes128_cipher_key));

  

  aes128_cycle_count_start = read_csr(cycle);
  aes128_insnret_start     = read_csr(instret);

    // perform key expansion in chain
  asm volatile ("vaeskf1.vi  v2,  v1, 0x1");
  asm volatile ("vaeskf1.vi  v3,  v2, 0x2");
  asm volatile ("vaeskf1.vi  v4,  v3, 0x3");
  asm volatile ("vaeskf1.vi  v5,  v4, 0x4");
  asm volatile ("vaeskf1.vi  v6,  v5, 0x5");
  asm volatile ("vaeskf1.vi  v7,  v6, 0x6");
  asm volatile ("vaeskf1.vi  v8,  v7, 0x7");
  asm volatile ("vaeskf1.vi  v9,  v8, 0x8");
  asm volatile ("vaeskf1.vi v10,  v9, 0x9");
  asm volatile ("vaeskf1.vi v11, v10, 0xA");

  // store result in next round key location
  asm volatile ("vse32.v v1,  (%0);" :: "r"(aes128_round_keys     ));
  asm volatile ("vse32.v v2,  (%0);" :: "r"(aes128_round_keys +  4));
  asm volatile ("vse32.v v3,  (%0);" :: "r"(aes128_round_keys +  8));
  asm volatile ("vse32.v v4,  (%0);" :: "r"(aes128_round_keys + 12));
  asm volatile ("vse32.v v5,  (%0);" :: "r"(aes128_round_keys + 16));
  asm volatile ("vse32.v v6,  (%0);" :: "r"(aes128_round_keys + 20));
  asm volatile ("vse32.v v7,  (%0);" :: "r"(aes128_round_keys + 24));
  asm volatile ("vse32.v v8,  (%0);" :: "r"(aes128_round_keys + 28));
  asm volatile ("vse32.v v9,  (%0);" :: "r"(aes128_round_keys + 32));
  asm volatile ("vse32.v v10, (%0);" :: "r"(aes128_round_keys + 36));
  asm volatile ("vse32.v v11, (%0);" :: "r"(aes128_round_keys + 40));

  aes128_cycle_count_end = read_csr(cycle);
  aes128_insnret_end     = read_csr(instret);

  

  asm volatile ("vle32.v v1, (%0);" :: "r"(aes256_cipher_key    ));
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys    ));

  asm volatile ("vle32.v v2, (%0);" :: "r"(aes256_cipher_key +  4));
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys +  4));

  

  aes256_cycle_count_start = read_csr(cycle);
  aes256_insnret_start     = read_csr(instret);

  // perform key expansion and store result
  asm volatile ("vaeskf2.vi v1, v2, 0x2");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys +  8));
  asm volatile ("vaeskf2.vi v2, v1, 0x3");
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys + 12));

  asm volatile ("vaeskf2.vi v1, v2, 0x4");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys + 16));
  asm volatile ("vaeskf2.vi v2, v1, 0x5");
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys + 20));
  asm volatile ("vaeskf2.vi v1, v2, 0x6");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys + 24));
  asm volatile ("vaeskf2.vi v2, v1, 0x7");
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys + 28));
  asm volatile ("vaeskf2.vi v1, v2, 0x8");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys + 32));
  asm volatile ("vaeskf2.vi v2, v1, 0x9");
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys + 36));
  asm volatile ("vaeskf2.vi v1, v2, 0xA");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys + 40));
  asm volatile ("vaeskf2.vi v2, v1, 0xB");
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys + 44));
  asm volatile ("vaeskf2.vi v1, v2, 0xC");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys + 48));
  asm volatile ("vaeskf2.vi v2, v1, 0xD");
  asm volatile ("vse32.v v2, (%0);" :: "r"(aes256_round_keys + 52));
  asm volatile ("vaeskf2.vi v1, v2, 0xE");
  asm volatile ("vse32.v v1, (%0);" :: "r"(aes256_round_keys + 56));

  aes256_cycle_count_end = read_csr(cycle);
  aes256_insnret_end     = read_csr(instret);

  // print aes128 results
  

  for (int key = 0; key < 44; key++) {
    
  }

  // print ase256 results
  

  for (int key = 0; key < 60; key++) {
    
  }    

  
  g_chk = 1;
  for (int rnd_key_wrd = 0; rnd_key_wrd < 44; rnd_key_wrd++) {
    if (aes128_round_keys[rnd_key_wrd] != aes128_reference_keys[rnd_key_wrd]) {
      
      fail_count++; if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk;
    }
  }

  
  g_chk = 2;
  for (int rnd_key_wrd = 0; rnd_key_wrd < 60; rnd_key_wrd++) {
    if (aes256_round_keys[rnd_key_wrd] != aes256_reference_keys[rnd_key_wrd]) {
      
      fail_count++; if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk;
    }
  }  

  if(fail_count) {
    
    return 1;
  } else {
    
    
    
    
    
    return 0;
  }

}

