// Ported from Marian sw/src/basic_sm4/basic_sm4.c (printf/UART/CSR perf stripped; see ../README.md)
/*
 * File        : basic_sm4.c
 * Test        : Basic test to exercise SM4 Encryption/Decryption hardware
 * Author(s)   : Endrit Isufi <endrit.isufi@tuni.fi>
 * Date        : 18-jul-2024
 * Description : Test to exercise the SM4 Vector Instructions i.e.
 *               vsm4k.vi
 *               vsm4r.vv
 *               vsm4r.vs
 */

#include "sm4.h"
#include "../common/crypto_common.h"
#include <stdint.h>
#include <stddef.h>

int test_main(void)
{
  volatile uint64_t AVL = TEST_VL;
  volatile uint64_t vl  = 0u;
  // count failures
  uint32_t fail_count = 0u;

  // performance counters
  volatile uint64_t sm_count_start, sm_count_end;
  volatile uint64_t sm_insnret_start, sm_insnret_end;

  
  
  /**************************  VSM4K.vi **********************/

  //initilise VRF to remove X's
  init_vrf();

  //set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);
  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(sm4_round_keys));

  
  sm_count_start = read_csr(cycle);
  sm_insnret_start     = read_csr(instret);
  asm volatile ("vsm4k.vi "VD", "VS2", 1u;");
  sm_count_end   = read_csr(cycle);
  sm_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(new_round_keys));

  fail_count += compare_u32_results((size_t)(vl), new_round_keys, ref_round_keys_0);

    // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    new_round_keys[i] = 0;
  }
  
  // print performance and clear counters
  
  
  sm_count_start    = 0;
  sm_count_end      = 0;
  sm_insnret_start  = 0;
  sm_insnret_end    = 0;

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(sm4_round_keys));
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(sm4_state0));

  
  sm_count_start = read_csr(cycle);
  sm_insnret_start     = read_csr(instret);
  asm volatile ("vsm4r.vv "VD", "VS2";");
  sm_count_end   = read_csr(cycle);
  sm_insnret_end       = read_csr(instret);


  asm volatile ("vse32.v "VD", (%0);" :: "r"(new_cipher));


  fail_count += compare_u32_results((size_t)(vl), new_cipher, ref_cipher_0);

    // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    new_cipher[i]     = 0;
  }

  // print performance and clear counters
  
  
  sm_count_start    = 0;
  sm_count_end      = 0;
  sm_insnret_start  = 0;
  sm_insnret_end    = 0;


  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(sm4_round_keys));
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(sm4_state0));

  
  sm_count_start = read_csr(cycle);
  sm_insnret_start     = read_csr(instret);
  asm volatile ("vsm4r.vs "VD", "VS2";");
  sm_count_end   = read_csr(cycle);
  sm_insnret_end       = read_csr(instret);


  asm volatile ("vse32.v "VD", (%0);" :: "r"(new_cipher));


  fail_count += compare_u32_results((size_t)(vl), new_cipher, ref_cipher_0);

    // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    new_cipher[i]     = 0;
  }

  // print performance and clear counters
  
  
  sm_count_start    = 0;
  sm_count_end      = 0;
  sm_insnret_start  = 0;
  sm_insnret_end    = 0;

  if(fail_count) {
    
    
    return 1;
  } else {    
    
    return 0;
  }
}


/*** FUNCTION DEFINITIONS ***/

void print_u32_arr(size_t elem_count, uint32_t* arr) {

  

  for(unsigned idx = 0; idx < elem_count; idx++ ){
    
  }
}

uint32_t compare_u32_results(size_t elem_count, uint32_t* result_arr, uint32_t* ref_arr) {
  g_chk++;

  uint32_t fail_count = 0;

  for (size_t elem = 0; elem < elem_count; elem++) {

    if (result_arr[elem] != ref_arr[elem]) {
      
      
      fail_count++; if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk;
    }
  }

  return fail_count;
}