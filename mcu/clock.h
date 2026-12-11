#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>

/* Clock tree knobs (Normal Scale 1, 3.3 V, HSI source) */
#define HSI_HZ              (16000000U)
#define PLL_M               (8U)
#define PLL_N               (180U)
#define PLL_P               (2U)
#define AHB_DIV             (1U)
#define APB1_DIV            (4U)
#define APB2_DIV            (2U)

/* Derived frequencies and Flash latency (RM0410 Table 7 @ 2.7-3.6 V) */
#define VCO_IN_HZ           (HSI_HZ / PLL_M)
#define VCO_OUT_HZ          (VCO_IN_HZ * PLL_N)
#define SYSCLK_HZ           (VCO_OUT_HZ / PLL_P)
#define HCLK_HZ             (SYSCLK_HZ / AHB_DIV)
#define PCLK1_HZ            (HCLK_HZ / APB1_DIV)
#define PCLK2_HZ            (HCLK_HZ / APB2_DIV)
#define FLASH_WAIT_STATES   ((HCLK_HZ - 1U) / 30000000U)

/* C99 compile-time hardware limit assertions */
#define CLOCK_STATIC_ASSERT(cond, name) \
typedef char clock_assert_##name[(cond) ? 1 : -1]

CLOCK_STATIC_ASSERT((PLL_M >= 2U) && (PLL_M <= 63U), pll_m_range);
CLOCK_STATIC_ASSERT((HSI_HZ % PLL_M) == 0U, pll_m_exact_div);
CLOCK_STATIC_ASSERT((PLL_N >= 50U) && (PLL_N <= 432U), pll_n_range);
CLOCK_STATIC_ASSERT((PLL_P == 2U) || (PLL_P == 4U) || (PLL_P == 6U) || (PLL_P == 8U), pll_p_valid);
CLOCK_STATIC_ASSERT((VCO_IN_HZ >= 1000000U) && (VCO_IN_HZ <= 2000000U), vco_in_range);
CLOCK_STATIC_ASSERT((VCO_OUT_HZ >= 100000000U) && (VCO_OUT_HZ <= 432000000U), vco_out_range);
CLOCK_STATIC_ASSERT((VCO_OUT_HZ % PLL_P) == 0U, pll_p_exact_div);
CLOCK_STATIC_ASSERT((SYSCLK_HZ > 0U) && (SYSCLK_HZ <= 180000000U), sysclk_scale1_max);
CLOCK_STATIC_ASSERT((AHB_DIV == 1U)   || (AHB_DIV == 2U)   || (AHB_DIV == 4U)   ||
                    (AHB_DIV == 8U)   || (AHB_DIV == 16U)  || (AHB_DIV == 64U)  ||
                    (AHB_DIV == 128U) || (AHB_DIV == 256U) || (AHB_DIV == 512U), ahb_div_valid);
CLOCK_STATIC_ASSERT((APB1_DIV == 1U) || (APB1_DIV == 2U) || (APB1_DIV == 4U) ||
                    (APB1_DIV == 8U) || (APB1_DIV == 16U), apb1_div_valid);
CLOCK_STATIC_ASSERT((APB2_DIV == 1U) || (APB2_DIV == 2U) || (APB2_DIV == 4U) ||
                    (APB2_DIV == 8U) || (APB2_DIV == 16U), apb2_div_valid);
CLOCK_STATIC_ASSERT(HCLK_HZ > 0U, hclk_nonzero);
CLOCK_STATIC_ASSERT(PCLK1_HZ <= 45000000U, pclk1_max);
CLOCK_STATIC_ASSERT(PCLK2_HZ <= 90000000U, pclk2_max);
CLOCK_STATIC_ASSERT(FLASH_WAIT_STATES <= 15U, flash_ws_range);

void clock_init(void);

#endif /* CLOCK_H */
