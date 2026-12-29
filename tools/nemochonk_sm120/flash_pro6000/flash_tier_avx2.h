// SPDX-License-Identifier: Apache-2.0
#pragma once
// Translation layer for flash_tier.cpp only. Do not include from CUDA or public ABI headers.
#if !defined(__AVX2__) || !defined(__FMA__) || defined(__AVX512F__)
#error "Flash AVX2 tier must be compiled with AVX2/FMA and without AVX-512"
#endif
#include <simde/x86/avx512.h>

// SIMDe v0.8.4 lacks these four convenience forms. Preserve instruction semantics.
static inline simde__mmask16 flash_cmpgt_epu32(simde__m512i a, simde__m512i b) {
    return simde_mm512_cmp_epu32_mask(a, b, SIMDE_MM_CMPINT_NLE);
}
static inline simde__mmask16 flash_cmplt_epu32(simde__m512i a, simde__m512i b) {
    return simde_mm512_cmp_epu32_mask(a, b, SIMDE_MM_CMPINT_LT);
}
static inline simde__mmask16 flash_mask_cmplt_epi32(simde__mmask16 k, simde__m512i a, simde__m512i b) {
    return k & simde_mm512_cmp_epi32_mask(a, b, SIMDE_MM_CMPINT_LT);
}
static inline simde__m512i flash_cvtepu8_epi16(__m256i a) {
    auto lo = _mm256_cvtepu8_epi16(_mm256_castsi256_si128(a));
    auto hi = _mm256_cvtepu8_epi16(_mm256_extracti128_si256(a, 1));
    return simde_mm512_inserti64x4(simde_mm512_castsi256_si512(lo), hi, 1);
}

// Only replace AVX-512 types/intrinsics after all standard and native headers.
#define __m512 simde__m512
#define __m512i simde__m512i
#define __mmask8 simde__mmask8
#define __mmask16 simde__mmask16
#define __mmask64 simde__mmask64
#undef _mm256_test_epi32_mask
#define _mm256_test_epi32_mask simde_mm256_test_epi32_mask
#undef _mm512_abs_epi32
#define _mm512_abs_epi32 simde_mm512_abs_epi32
#undef _mm512_add_epi32
#define _mm512_add_epi32 simde_mm512_add_epi32
#undef _mm512_add_ps
#define _mm512_add_ps simde_mm512_add_ps
#undef _mm512_and_ps
#define _mm512_and_ps simde_mm512_and_ps
#undef _mm512_and_si512
#define _mm512_and_si512 simde_mm512_and_si512
#undef _mm512_castps512_ps256
#define _mm512_castps512_ps256 simde_mm512_castps512_ps256
#undef _mm512_castps_si512
#define _mm512_castps_si512 simde_mm512_castps_si512
#undef _mm512_castsi256_si512
#define _mm512_castsi256_si512 simde_mm512_castsi256_si512
#undef _mm512_castsi512_ps
#define _mm512_castsi512_ps simde_mm512_castsi512_ps
#undef _mm512_castsi512_si256
#define _mm512_castsi512_si256 simde_mm512_castsi512_si256
#undef _mm512_cmp_ps_mask
#define _mm512_cmp_ps_mask simde_mm512_cmp_ps_mask
#undef _mm512_cmpge_epu32_mask
#define _mm512_cmpge_epu32_mask simde_mm512_cmpge_epu32_mask
#undef _mm512_cmpgt_epi32_mask
#define _mm512_cmpgt_epi32_mask simde_mm512_cmpgt_epi32_mask
#undef _mm512_cvtepi32_epi8
#define _mm512_cvtepi32_epi8 simde_mm512_cvtepi32_epi8
#undef _mm512_cvtepi32_ps
#define _mm512_cvtepi32_ps simde_mm512_cvtepi32_ps
#undef _mm512_cvtepu16_epi32
#define _mm512_cvtepu16_epi32 simde_mm512_cvtepu16_epi32
#undef _mm512_cvtepu8_epi32
#define _mm512_cvtepu8_epi32 simde_mm512_cvtepu8_epi32
#undef _mm512_cvtps_epi32
#define _mm512_cvtps_epi32 simde_mm512_cvtps_epi32
#undef _mm512_div_ps
#define _mm512_div_ps simde_mm512_div_ps
#undef _mm512_dpbusd_epi32
#define _mm512_dpbusd_epi32 simde_mm512_dpbusd_epi32
#undef _mm512_extracti64x4_epi64
#define _mm512_extracti64x4_epi64 simde_mm512_extracti64x4_epi64
#undef _mm512_fmadd_ps
#define _mm512_fmadd_ps simde_mm512_fmadd_ps
#undef _mm512_inserti64x4
#define _mm512_inserti64x4 simde_mm512_inserti64x4
#undef _mm512_load_ps
#define _mm512_load_ps simde_mm512_load_ps
#undef _mm512_load_si512
#define _mm512_load_si512 simde_mm512_load_si512
#undef _mm512_loadu_si512
#define _mm512_loadu_si512 simde_mm512_loadu_si512
#undef _mm512_mask_add_epi32
#define _mm512_mask_add_epi32 simde_mm512_mask_add_epi32
#undef _mm512_mask_mov_epi32
#define _mm512_mask_mov_epi32 simde_mm512_mask_mov_epi32
#undef _mm512_mask_mov_epi8
#define _mm512_mask_mov_epi8 simde_mm512_mask_mov_epi8
#undef _mm512_mask_mov_ps
#define _mm512_mask_mov_ps simde_mm512_mask_mov_ps
#undef _mm512_maskz_mov_ps
#define _mm512_maskz_mov_ps simde_mm512_maskz_mov_ps
#undef _mm512_maskz_slli_epi32
#define _mm512_maskz_slli_epi32 simde_mm512_maskz_slli_epi32
#undef _mm512_max_ps
#define _mm512_max_ps simde_mm512_max_ps
#undef _mm512_min_epi32
#define _mm512_min_epi32 simde_mm512_min_epi32
#undef _mm512_min_epu32
#define _mm512_min_epu32 simde_mm512_min_epu32
#undef _mm512_min_ps
#define _mm512_min_ps simde_mm512_min_ps
#undef _mm512_movepi8_mask
#define _mm512_movepi8_mask simde_mm512_movepi8_mask
#undef _mm512_mul_ps
#define _mm512_mul_ps simde_mm512_mul_ps
#undef _mm512_or_si512
#define _mm512_or_si512 simde_mm512_or_si512
#undef _mm512_permutex2var_epi8
#define _mm512_permutex2var_epi8 simde_mm512_permutex2var_epi8
#undef _mm512_reduce_max_ps
#define _mm512_reduce_max_ps simde_mm512_reduce_max_ps
#undef _mm512_roundscale_ps
#define _mm512_roundscale_ps simde_mm512_roundscale_ps
#undef _mm512_scalef_ps
#define _mm512_scalef_ps simde_mm512_scalef_ps
#undef _mm512_set1_epi16
#define _mm512_set1_epi16 simde_mm512_set1_epi16
#undef _mm512_set1_epi32
#define _mm512_set1_epi32 simde_mm512_set1_epi32
#undef _mm512_set1_epi8
#define _mm512_set1_epi8 simde_mm512_set1_epi8
#undef _mm512_set1_ps
#define _mm512_set1_ps simde_mm512_set1_ps
#undef _mm512_setzero_ps
#define _mm512_setzero_ps simde_mm512_setzero_ps
#undef _mm512_setzero_si512
#define _mm512_setzero_si512 simde_mm512_setzero_si512
#undef _mm512_shuffle_epi8
#define _mm512_shuffle_epi8 simde_mm512_shuffle_epi8
#undef _mm512_shuffle_f32x4
#define _mm512_shuffle_f32x4 simde_mm512_shuffle_f32x4
#undef _mm512_shuffle_i32x4
#define _mm512_shuffle_i32x4 simde_mm512_shuffle_i32x4
#undef _mm512_slli_epi16
#define _mm512_slli_epi16 simde_mm512_slli_epi16
#undef _mm512_slli_epi32
#define _mm512_slli_epi32 simde_mm512_slli_epi32
#undef _mm512_srli_epi32
#define _mm512_srli_epi32 simde_mm512_srli_epi32
#undef _mm512_store_ps
#define _mm512_store_ps simde_mm512_store_ps
#undef _mm512_store_si512
#define _mm512_store_si512 simde_mm512_store_si512
#undef _mm512_sub_epi32
#define _mm512_sub_epi32 simde_mm512_sub_epi32
#undef _mm512_sub_ps
#define _mm512_sub_ps simde_mm512_sub_ps
#undef _mm512_ternarylogic_epi32
#define _mm512_ternarylogic_epi32 simde_mm512_ternarylogic_epi32
#undef _mm512_test_epi32_mask
#define _mm512_test_epi32_mask simde_mm512_test_epi32_mask
#undef _mm512_unpackhi_epi32
#define _mm512_unpackhi_epi32 simde_mm512_unpackhi_epi32
#undef _mm512_unpackhi_epi64
#define _mm512_unpackhi_epi64 simde_mm512_unpackhi_epi64
#undef _mm512_unpacklo_epi32
#define _mm512_unpacklo_epi32 simde_mm512_unpacklo_epi32
#undef _mm512_unpacklo_epi64
#define _mm512_unpacklo_epi64 simde_mm512_unpacklo_epi64
#undef _mm512_cmpgt_epu32_mask
#define _mm512_cmpgt_epu32_mask flash_cmpgt_epu32
#undef _mm512_cmplt_epu32_mask
#define _mm512_cmplt_epu32_mask flash_cmplt_epu32
#undef _mm512_mask_cmplt_epi32_mask
#define _mm512_mask_cmplt_epi32_mask flash_mask_cmplt_epi32
#undef _mm512_cvtepu8_epi16
#define _mm512_cvtepu8_epi16 flash_cvtepu8_epi16
