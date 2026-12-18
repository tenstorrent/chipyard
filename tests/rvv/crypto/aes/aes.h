/*
 * File      : basic_aes.h
 * Test      : Basic AES
 * Author(s) : Tom Szymkowiak <thomas.szymkowiak@tuni.fi>
 * Date      : 17-jun-2024
 * Description: Declarations, types and constants to support the basic_aes test
 */

#ifndef __BASIC_AES_H__
#define __BASIC_AES_H__

#include <stdint.h>
#include <stddef.h>

// vector reg used for vd
#define VD  "v1"
// vector reg used for v2
#define VS2 "v2"
// vector reg used for v3 (unused in AES)
#define VS1 "v3"

// element size used in test
#define TEST_VL 8
// vaesz.vs vl: 4 (1 element group) by default; -DVAESZ_MULTI_EG=1 runs vl=8 (spec-correct; fails on Whisper 1.809)
#ifdef VAESZ_MULTI_EG
#define VAESZ_AVL TEST_VL
#else
#define VAESZ_AVL 4
#endif

/************** VAESZ.VS *************/

// round state
static uint32_t aesz_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x55088014, 0x2A84400A, 0x15422005, 0xA9A11002, 0x54D08801, 0x89684400, 0x44B42200, 0x225A1100
};

// round key
static uint32_t aesz_round_key[TEST_VL] __attribute__((aligned(16))) = {
  0x0112D088, 0x00896844, 0x0044B422, 0x00225A11, 0xA3112D08, 0x51889684, 0x28C44B42, 0x146225A1
};

// new round state (actual)
static uint32_t aesz_new_round_state[TEST_VL] __attribute__((aligned(16))) = {0};

// new round state (reference)
static uint32_t aesz_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x541A509C, 0x2A0D284E, 0x15069427, 0xA9834A13, 0x55C25889, 0x89E12C44, 0x44F09622, 0x22784B11
};

/************** VAESEM.VS/VV *************/

// round state
static uint32_t aesem_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x55088014, 0x2A84400A, 0x15422005, 0xA9A11002, 0x54D08801, 0x89684400, 0x44B42200, 0x225A1100
};

// round key
static uint32_t aesem_round_key[TEST_VL] __attribute__((aligned(16))) = {
  0x0112D088, 0x00896844, 0x0044B422, 0x00225A11, 0xA3112D08, 0x51889684, 0x28C44B42, 0x146225A1
};

// new round state (actual)
static uint32_t aesem_new_round_state[TEST_VL] __attribute__((aligned(16))) = {0};

// new round state (reference)
static uint32_t aesem_vs_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x8CD79F83, 0xCF22D086, 0x96B1E564, 0xB9CD14B5, 0x2EDA8543, 0xC87ECFB2, 0x02B7FFAE, 0x12227EDE
};

// new round state (reference)
static uint32_t aesem_vv_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x8CD79F83, 0xCF22D086, 0x96B1E564, 0xB9CD14B5, 0x8CD978C3, 0x997F3172, 0x2A3700CE, 0x0662016E
};

/************** VAESEF.VS/VV *************/

// round state
static uint32_t aesef_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x55088014, 0x2A84400A, 0x15422005, 0xA9A11002, 0x54D08801, 0x89684400, 0x44B42200, 0x225A1100
};

// round key
static uint32_t aesef_round_key[TEST_VL] __attribute__((aligned(16))) = {
  0x0112D088, 0x00896844, 0x0044B422, 0x00225A11, 0xA3112D08, 0x51889684, 0x28C44B42, 0x146225A1
};

// new round state (actual)
static uint32_t aesef_new_round_state[TEST_VL] __attribute__((aligned(16))) = {0};

// new round state (reference)
static uint32_t aesef_vs_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0xD23ED972, 0xFCBBDF23, 0xE5747E49, 0x597D9766, 0x929FCBF4, 0x2037FB27, 0xA7343641, 0x1B679E72
};

// new round state (reference)
static uint32_t aesef_vv_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0xD23ED972, 0xFCBBDF23, 0xE5747E49, 0x597D9766, 0x309C3674, 0x713605E7, 0x8FB4C921, 0x0F27E1C2
};

/************** VAESDM.VS/VV *************/

// round state
static uint32_t aesdm_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x55088014, 0x2A84400A, 0x15422005, 0xA9A11002, 0x54D08801, 0x89684400, 0x44B42200, 0x225A1100
};

// round key
static uint32_t aesdm_round_key[TEST_VL] __attribute__((aligned(16))) = {
  0x0112D088, 0x00896844, 0x0044B422, 0x00225A11, 0xA3112D08, 0x51889684, 0x28C44B42, 0x146225A1
};

// new round state (actual)
static uint32_t aesdm_new_round_state[TEST_VL] __attribute__((aligned(16))) = {0};

// new round state (reference)
static uint32_t aesdm_vs_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x8C18316A, 0xF82F5A6F, 0x37F06138, 0x673275D5, 0x6B849AE0, 0x95C3B741, 0xCA37939C, 0xAC11CED6
};

// new round state (reference)
static uint32_t aesdm_vv_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x8C18316A, 0xF82F5A6F, 0x37F06138, 0x673275D5, 0x8C8281C6, 0x447815E7, 0x97C577E0, 0x733B5721
};

/************** VAESDF.VS/VV *************/

// round state
static uint32_t aesdf_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x55088014, 0x2A84400A, 0x15422005, 0xA9A11002, 0x54D08801, 0x89684400, 0x44B42200, 0x225A1100
};

// round key
static uint32_t aesdf_round_key[TEST_VL] __attribute__((aligned(16))) = {
  0x0112D088, 0x00896844, 0x0044B422, 0x00225A11, 0xA3112D08, 0x51889684, 0x28C44B42, 0x146225A1
};

// new round state (actual)
static uint32_t aesdf_new_round_state[TEST_VL] __attribute__((aligned(16))) = {0};

// new round state (reference)
static uint32_t aesdf_vs_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x94E4AC13, 0x2F7852E7, 0xB7FBC614, 0xED6D0E7B, 0xF3D43381, 0x86CFFF16, 0x94243270, 0xFDD5CE43
};

// new round state (reference)
static uint32_t aesdf_vv_ref_round_state[TEST_VL] __attribute__((aligned(16))) = {
  0x94E4AC13, 0x2F7852E7, 0xB7FBC614, 0xED6D0E7B, 0x51D7CE01, 0xD7CE01D6, 0xBCA4CD10, 0xE995B1F3
};

/************** Function Declarations *************/

/**
 * @brief helper to print u32 elements within array in format [idx] - value
 * 
 * @param elem_count number of array elements to print
 * @param arr pointer to array
 */
void print_u32_arr(size_t elem_count, uint32_t* arr);

/**
 * @brief Compare elements of two different arrays and report if discrepancies 
 * exist.
 * 
 * @param elem_count number of elements in the arrays (arrays must be the same size)
 * @param result_arr first array
 * @param ref_arr second array
 * @return uint32_t number of failed comparisons
 */
uint32_t compare_u32_results(size_t elem_count, uint32_t* result_arr, uint32_t* ref_arr);

#endif