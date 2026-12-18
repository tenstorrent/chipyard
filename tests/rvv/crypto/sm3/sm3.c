// Ported from Marian sw/src/basic_sm3/basic_sm3.c (printf/UART/CSR perf stripped; see ../README.md)
/*
 * File        : basic_sm3.c
 * Test        : Basic test to exercise AES Encryption/Decryption hardware
 * Author(s)   : Endrit Isufi <endrit.isufi@tuni.fi>
 * Date        : 18-jul-2024
 * Description : Test to exercise the SM4 Vector Instructions i.e.
 *               vsm3c.vi
 *               vsm3me.vv
 * 
 * NOTE: SM3 specs presents words in big-endian
 */

#include "sm3.h"
#include "../common/crypto_common.h"
#include <stdint.h>
#include <stddef.h>


int test_main(void){
  volatile uint64_t AVL = TEST_VL;
  volatile uint64_t vl  = 0u;
  // count failures
  uint32_t fail_count = 0u;

  // performance counters
  volatile uint64_t sm_count_start, sm_count_end;
  volatile uint64_t sm_insnret_start, sm_insnret_end;

  //initilise VRF to remove X's
  init_vrf();

  //set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);
  

  


  /*--------------vsm3me.vv--------------------*/
  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(message_words_0));
  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(message_words_1));

  
  sm_count_start = read_csr(cycle);
  sm_insnret_start     = read_csr(instret);
  asm volatile ("vsm3me.vv "VD", "VS2", "VS1";");
  sm_count_end   = read_csr(cycle);
  sm_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(result));

  fail_count += compare_u32_results((size_t)(vl), result, message_words_ref_1);

    // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    result[i] = 0;
  }
  
  // print performance and clear counters
  
  
  sm_count_start    = 0;
  sm_count_end      = 0;
  sm_insnret_start  = 0;
  sm_insnret_end    = 0;

  
/**************************  VSM3c.vi **********************/

/*--------------vsm3c.vi--------------------*/
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(current_state_big_endian));
  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(message_words_0));

  
  sm_count_start = read_csr(cycle);
  sm_insnret_start     = read_csr(instret);
  asm volatile ("vsm3c.vi "VD", "VS2", 0;");
  sm_count_end   = read_csr(cycle);
  sm_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(result));

  fail_count += compare_u32_results((size_t)(vl), result, next_state_big_endian);

    // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    result[i] = 0;
  }
  
  // print performance and clear counters
  
  
  sm_count_start    = 0;
  sm_count_end      = 0;
  sm_insnret_start  = 0;
  sm_insnret_end    = 0;

/*======================================================*/

    //report results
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
