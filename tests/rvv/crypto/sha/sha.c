// Ported from Marian sw/src/basic_sha/basic_sha.c (printf/UART/CSR perf stripped; see ../README.md)
/*
 * File        : basic_sha.c
 * Test        : Basic test to exercise SHA-2 hash hardware
 * Author(s)   : Tom Szymkowiak <thomas.szymkowiak@tuni.fi>
 * Date        : 19-jun-2024
 * Description : Test to exercise the SHA-2 Vector Instructions i.e.
 *               vsha2ch.vv (SEW32 + SEW64),
 *               vsha2cl.vv (SEW32 + SEW64),
 *               vsha2ms.vv (SEW32 + SEW64)
 */

#include "../common/crypto_common.h"
#include <stdint.h>


#include "sha.h"

int test_main(void) {

  volatile uint64_t AVL = TEST_VL;
  volatile uint64_t vl  = 0;
  // monitor failures throughout test execution           
  uint32_t fail_count = 0;

  

  /************************ VSHA2CH.VV (SEW32) ************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // configure vtype
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(sha2_c_state_0_32));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(sha2_c_state_1_32));
  
  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(sha2_msg_sched_32));

  
  asm volatile ("vsha2ch.vv "VD",  "VS2", "VS1);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(sha2_n_state_32));

  fail_count += compare_u32_results((size_t)(vl), sha2_n_state_32, sha2_n_state_hi_ref_32);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    sha2_n_state_32[i] = 0;
  }

  /************************ VSHA2CL.VV (SEW32) ************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // configure vtype
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(sha2_c_state_0_32));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(sha2_c_state_1_32));
  
  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(sha2_msg_sched_32));

  
  asm volatile ("vsha2cl.vv "VD",  "VS2", "VS1);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(sha2_n_state_32));

  fail_count += compare_u32_results((size_t)(vl), sha2_n_state_32, sha2_n_state_lo_ref_32);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    sha2_n_state_32[i] = 0;
  }

  /************************ VSHA2CH.VV (SEW64) ************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // configure vtype
  vl = __riscv_vsetvl_e64m1(AVL);

  

  
  asm volatile ("vle64.v "VD", (%0);" :: "r"(sha2_c_state_0_64));

  
  asm volatile ("vle64.v "VS2", (%0);" :: "r"(sha2_c_state_1_64));
  
  
  asm volatile ("vle64.v "VS1", (%0);" :: "r"(sha2_msg_sched_64));

  
  asm volatile ("vsha2ch.vv "VD",  "VS2", "VS1);

  
  asm volatile ("vse64.v "VD", (%0);" :: "r"(sha2_n_state_64));

  fail_count += compare_u64_results((size_t)(vl), sha2_n_state_64, sha2_n_state_hi_ref_64);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    sha2_n_state_64[i] = 0;
  }

  /************************ VSHA2CL.VV (SEW64) ************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // configure vtype
  vl = __riscv_vsetvl_e64m1(AVL);

  

  
  asm volatile ("vle64.v "VD", (%0);" :: "r"(sha2_c_state_0_64));

  
  asm volatile ("vle64.v "VS2", (%0);" :: "r"(sha2_c_state_1_64));
  
  
  asm volatile ("vle64.v "VS1", (%0);" :: "r"(sha2_msg_sched_64));

  
  asm volatile ("vsha2cl.vv "VD",  "VS2", "VS1);

  
  asm volatile ("vse64.v "VD", (%0);" :: "r"(sha2_n_state_64));

  fail_count += compare_u64_results((size_t)(vl), sha2_n_state_64, sha2_n_state_lo_ref_64);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    sha2_n_state_64[i] = 0;
  }

  /************************ VSHA2MS.VV (SEW32) ************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // configure vtype
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(sha2_msg_0_32));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(sha2_msg_1_32));
  
  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(sha2_msg_2_32));

  
  asm volatile ("vsha2ms.vv "VD",  "VS2", "VS1);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(sha2_msg_3_32));

  fail_count += compare_u32_results((size_t)(vl), sha2_msg_3_32, sha2_msg_3_ref_32);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    sha2_n_state_32[i] = 0;
  }

  /************************ VSHA2MS.VV (SEW64) ************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // configure vtype
  vl = __riscv_vsetvl_e64m1(AVL);

  

  
  asm volatile ("vle64.v "VD", (%0);" :: "r"(sha2_msg_0_64));

  
  asm volatile ("vle64.v "VS2", (%0);" :: "r"(sha2_msg_1_64));
  
  
  asm volatile ("vle64.v "VS1", (%0);" :: "r"(sha2_msg_2_64));

  
  asm volatile ("vsha2ms.vv "VD",  "VS2", "VS1);

  
  asm volatile ("vse64.v "VD", (%0);" :: "r"(sha2_msg_3_64));

  fail_count += compare_u64_results((size_t)(vl), sha2_msg_3_64, sha2_msg_3_ref_64);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    sha2_n_state_32[i] = 0;
  }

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

void print_u64_arr(size_t elem_count, uint64_t* arr) {

  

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

uint32_t compare_u64_results(size_t elem_count, uint64_t* result_arr, uint64_t* ref_arr) {
  g_chk++;

  uint32_t fail_count = 0;

  for (size_t elem = 0; elem < elem_count; elem++) {

    if (result_arr[elem] != ref_arr[elem]) {
      
      
      fail_count++; if (!g_first_fail) g_first_fail = g_chk; g_fail_mask |= 1ull << g_chk;
    }
  }

  return fail_count;
}