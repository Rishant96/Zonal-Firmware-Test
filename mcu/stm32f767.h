#ifndef STM32F767_H
#define STM32F767_H

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))

/* Peripheral base addresses (RM0410 Table 1) */
#define RCC_BASE                (0x40023800U)
#define FLASH_IF_BASE           (0x40023C00U)

/* RCC registers */
#define RCC_CR                  REG32(RCC_BASE + 0x00U)
#define RCC_PLLCFGR             REG32(RCC_BASE + 0x04U)
#define RCC_CFGR                REG32(RCC_BASE + 0x08U)

/* FLASH interface registers */
#define FLASH_ACR               REG32(FLASH_IF_BASE + 0x00U)

/* RCC_CR bits */
#define RCC_CR_HSION            (1U << 0)
#define RCC_CR_HSIRDY           (1U << 1)
#define RCC_CR_PLLON            (1U << 24)
#define RCC_CR_PLLRDY           (1U << 25)

/* RCC_PLLCFGR bitfields */
#define RCC_PLLCFGR_PLLM_POS    (0U)
#define RCC_PLLCFGR_PLLM_MASK   (0x3FU  << RCC_PLLCFGR_PLLM_POS)
#define RCC_PLLCFGR_PLLN_POS    (6U)
#define RCC_PLLCFGR_PLLN_MASK   (0x1FFU << RCC_PLLCFGR_PLLN_POS)
#define RCC_PLLCFGR_PLLP_POS    (16U)
#define RCC_PLLCFGR_PLLP_MASK   (0x3U   << RCC_PLLCFGR_PLLP_POS)
#define RCC_PLLCFGR_PLLSRC_POS  (22U)
#define RCC_PLLCFGR_PLLSRC_MASK (1U     << RCC_PLLCFGR_PLLSRC_POS)

#define RCC_PLLSRC_HSI          (0U)
#define RCC_PLLSRC_HSE          (1U)

/* RCC_CFGR bitfields */
#define RCC_CFGR_SW_POS         (0U)
#define RCC_CFGR_SW_MASK        (0x3U << RCC_CFGR_SW_POS)
#define RCC_CFGR_SWS_POS        (2U)
#define RCC_CFGR_SWS_MASK       (0x3U << RCC_CFGR_SWS_POS)
#define RCC_CFGR_HPRE_POS       (4U)
#define RCC_CFGR_HPRE_MASK      (0xFU << RCC_CFGR_HPRE_POS)
#define RCC_CFGR_PPRE1_POS      (10U)
#define RCC_CFGR_PPRE1_MASK     (0x7U << RCC_CFGR_PPRE1_POS)
#define RCC_CFGR_PPRE2_POS      (13U)
#define RCC_CFGR_PPRE2_MASK     (0x7U << RCC_CFGR_PPRE2_POS)

#define RCC_SW_HSI              (0U)
#define RCC_SW_HSE              (1U)
#define RCC_SW_PLL              (2U)

/* AHB prescaler encoding (RM0410 RCC_CFGR.HPRE: no /32 divider exists) */
#define RCC_AHB_PRESC_BITS(div)  \
(((div) == 1U)   ? 0x0U :    \
((div) == 2U)   ? 0x8U :    \
((div) == 4U)   ? 0x9U :    \
((div) == 8U)   ? 0xAU :    \
((div) == 16U)  ? 0xBU :    \
((div) == 64U)  ? 0xCU :    \
((div) == 128U) ? 0xDU :    \
((div) == 256U) ? 0xEU :    \
((div) == 512U) ? 0xFU : 0xFFU)

/* APB prescaler encoding (RM0410 RCC_CFGR.PPRE1/PPRE2) */
#define RCC_APB_PRESC_BITS(div) \
(((div) == 1U)  ? 0x0U :    \
((div) == 2U)  ? 0x4U :    \
((div) == 4U)  ? 0x5U :    \
((div) == 8U)  ? 0x6U :    \
((div) == 16U) ? 0x7U : 0xFFU)

/* FLASH_ACR bitfields */
#define FLASH_ACR_LATENCY_POS   (0U)
#define FLASH_ACR_LATENCY_MASK  (0xFU << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_PRFTEN        (1U   << 8)
#define FLASH_ACR_ARTEN         (1U   << 9)

#endif /* STM32F767_H */
