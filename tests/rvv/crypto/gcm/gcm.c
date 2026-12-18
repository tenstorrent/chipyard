// Ported from Marian sw/src/basic_gcm/basic_gcm.c (printf/UART/CSR perf stripped; see ../README.md)
/*
 * File        : basic_gcm.c
 * Test        : AES-GCM
 * Author(s)   : Tom Szymkowiak <thomas.szymkowiak@tuni.fi>
 * Date        : 25-jun-2024
 * Description : Basic tests to exercise AES-GCM instructions i.e.
 *              vghsh.vv
 *              vgmul.vv
 */

#include "../common/crypto_common.h"
#include <stdint.h>
#include <stddef.h>


#include "gcm.h"


int test_main(void) {

  volatile uint64_t AVL = TEST_VL;
  volatile uint64_t vl  = 0;
  // monitor failures throughout test execution           
  uint32_t fail_count = 0;

  

  /**************************** VGHSH.VV ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(gcm_part_hash));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(gcm_hash_skey));

  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(gcm_cipher_text));

  
  asm volatile ("vghsh.vv "VD", "VS2", "VS1);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(gcm_new_part_hash));

  fail_count += compare_u32_results((size_t)(vl), gcm_new_part_hash, gcm_ref_new_part_hash);

  /**************************** VGMUL.VV ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(gcm_multiplier));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(gcm_multiplicand));

  
  asm volatile ("vgmul.vv "VD", "VS2);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(gcm_product));

  fail_count += compare_u32_results((size_t)(vl), gcm_product, gcm_ref_product);

  /**************************** Report Results ***************************/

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