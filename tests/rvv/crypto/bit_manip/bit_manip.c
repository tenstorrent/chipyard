// Ported from Marian sw/src/basic_bit_manip/basic_bit_manip.c (printf/UART/CSR perf stripped; see ../README.md)
/*
 * File        : basic_bit_manip.c
 * Test        : Vector Cryptography Bit Manipulation
 * Author(s)   : Tom Szymkowiak <thomas.szymkowiak@tuni.fi>
 * Date        : 20-jun-2024
 * Description : Test to exercise the AES Encryption Vector Instructions i.e.
 *              vandn.vv
 *              vandn.vx
 *              vbrev8.v
 *              vrev8.v
 *              vrol.vv
 *              vrol.vx
 *              vror.vv
 *              vror.vx
 *              vror.vi
 */

#include "../common/crypto_common.h"
#include <stdint.h>
#include <stddef.h>


#include "bit_manip.h"

int test_main(void) {

  volatile uint64_t AVL = TEST_VL;
  volatile uint64_t vl  = 0;
  // monitor failures throughout test execution           
  uint32_t fail_count = 0;

  

  /**************************** VANDN.VV ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(vandn_vv_op1));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vandn_vv_op2));

  
  asm volatile ("vandn.vv "VD", "VS2","VS1); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vandn_result));

  fail_count += compare_u32_results((size_t)(vl), vandn_result, vandn_vv_ref_result);

  /**************************** VANDN.VX ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vandn_vv_op2));

  
  asm volatile ("vandn.vx "VD", "VS2", %0;" :: "r"(vandn_vx_op1)); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vandn_result));

  fail_count += compare_u32_results((size_t)(vl), vandn_result, vandn_vx_ref_result);

  /********************* VBREV8 *********************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vbrev8_input));

  
  asm volatile ("vbrev8.v "VD", "VS2); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vbrev8_result));

  fail_count += compare_u32_results((size_t)(vl), vbrev8_result, vbrev8_ref_result);

  /********************* VREV8 *********************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vrev8_input));

  
  asm volatile ("vrev8.v "VD", "VS2); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vrev8_result));

  fail_count += compare_u32_results((size_t)(vl), vrev8_result, vrev8_ref_result);

  /**************************** VROL.VV ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(vrol_vv_rot_amount));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vrol_vv_data));

  
  asm volatile ("vrol.vv "VD", "VS2", "VS1); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vrol_result));

  fail_count += compare_u32_results((size_t)(vl), vrol_result, vrol_vv_ref_result);

  /**************************** VROL.VX ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vrol_vv_data));

  
  asm volatile ("vrol.vx "VD", "VS2", %0;" :: "r"(vrol_vx_rot_amount)); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vrol_result));

  fail_count += compare_u32_results((size_t)(vl), vrol_result, vrol_vx_ref_result);

  /**************************** VROR.VV ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS1", (%0);" :: "r"(vror_vv_rot_amount));

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vror_vv_data));

  
  asm volatile ("vror.vv "VD", "VS2","VS1); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vror_result));

  fail_count += compare_u32_results((size_t)(vl), vror_result, vror_vv_ref_result);

  /**************************** VROR.VX ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vror_vv_data));

  
  asm volatile ("vror.vx "VD", "VS2", %0;" :: "r"(vror_vx_rot_amount)); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vror_result));

  fail_count += compare_u32_results((size_t)(vl), vror_result, vror_vx_ref_result);

  /**************************** VROR.VI ***************************/

  

  // initialise VRF with zeroes
  init_vrf();

  // set vtype to SEW32, M1
  vl = __riscv_vsetvl_e32m1(AVL);

  

  
  asm volatile ("vle32.v "VS2", (%0);" :: "r"(vror_vv_data));

  
  asm volatile ("vror.vi "VD", "VS2", 0x8;"); // Todo: test masking

  
  asm volatile ("vse32.v "VD", (%0);" :: "r"(vror_result));

  fail_count += compare_u32_results((size_t)(vl), vror_result, vror_vi_ref_result);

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