// Ported from Marian sw/src/basic_aes/basic_aes.c (printf/UART/CSR perf stripped; see ../README.md)
/*
 * File        : basic_aes.c
 * Test        : Basic test to exercise AES Encryption/Decryption hardware
 * Author(s)   : Tom Szymkowiak <thomas.szymkowiak@tuni.fi>
 * Date        : 17-jun-2024
 * Description : Test to exercise the AES Vector Instructions i.e.
 *               vaesz.vs
 *               vaesem.vs
 *               vaesem.vv
 *               vaesef.vs
 *               vaesef.vv
 *               vaesdm.vs
 *               vaesdm.vv
 *               vaesdf.vs
 *               vaesdf.vv
 */

#include "../common/crypto_common.h"
#include <stdint.h>
#include <stddef.h>


#include "aes.h"


int test_main(void) {

  volatile uint64_t AVL = TEST_VL;
  volatile uint64_t vl  = 0;
  // monitor failures throughout test execution           
  uint32_t fail_count = 0;

  // performance counters
  volatile uint64_t aes_cycle_count_start, aes_cycle_count_end;
  volatile uint64_t aes_insnret_start, aes_insnret_end;

  

  /**************************** VAESZ.VS ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(VAESZ_AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesz_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesz_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesz.vs "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);
  
  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesz_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesz_new_round_state, aesz_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesz_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESEM.VS ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesem_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesem_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesem.vs "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesem_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesem_new_round_state, aesem_vs_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesem_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESEM.VV ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesem_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesem_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesem.vv "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesem_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesem_new_round_state, aesem_vv_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesem_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESEF.VS ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesef_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesef_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesef.vs "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesef_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesef_new_round_state, aesef_vs_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesef_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESEF.VV ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesef_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesef_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesef.vv "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesef_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesef_new_round_state, aesef_vv_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesef_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESDM.VS ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesdm_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesdm_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesdm.vs "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesdm_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesdm_new_round_state, aesdm_vs_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesdm_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESDM.VV ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesdm_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesdm_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesdm.vv "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesdm_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesdm_new_round_state, aesdm_vv_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesdm_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESDF.VS ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesdf_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesdf_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesdf.vs "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesdf_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesdf_new_round_state, aesdf_vs_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesdf_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

  /**************************** VAESDF.VV ***************************/

  

  // initialise VRF to remove x's
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  
  
  
  asm volatile ("vle32.v "VD", (%0);" :: "r"(aesdf_round_state));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(aesdf_round_key));

  
  aes_cycle_count_start = read_csr(cycle);
  aes_insnret_start     = read_csr(instret);
  asm volatile ("vaesdf.vv "VD", "VS2);
  aes_cycle_count_end   = read_csr(cycle);
  aes_insnret_end       = read_csr(instret);

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(aesdf_new_round_state));

  fail_count += compare_u32_results((size_t)(vl), aesdf_new_round_state, aesdf_vv_ref_round_state);

  // clear result arr
  for (unsigned i = 0; i < vl; i++) {
    aesdf_new_round_state[i] = 0;
  }

  // print performance and clear counters
  
  
  aes_cycle_count_start = 0;
  aes_cycle_count_end   = 0;
  aes_insnret_start     = 0;
  aes_insnret_end       = 0;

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