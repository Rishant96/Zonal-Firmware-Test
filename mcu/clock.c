#include "clock.h"

/* Register helper macro */
#define REG32(addr) (*(volatile uint32_t *)(addr))

/* Base addresses (RM0410 Table 1) */
#define RCC_BASE        (0x40023800U)
#define FLASH_IF_BASE   (0x40023C00U)

/* RCC registers */
#define RCC_CR          REG32(RCC_BASE + 0x00U)
#define RCC_PLLCFGR     REG32(RCC_BASE + 0x04U)
#define RCC_CFGR        REG32(RCC_BASE + 0x08U)

/* FLASH interface registers */
#define FLASH_ACR       REG32(FLASH_IF_BASE + 0x00U)

/* RCC_CR bits */
#define RCC_CR_HSION    (1U << 0)
#define RCC_CR_HSIRDY   (1U << 1)
#define RCC_CR_PLLON    (1U << 24)
#define RCC_CR_PLLRDY   (1U << 25)

/* RCC_PLLCFGR bitfields */
#define RCC_PLLCFGR_PLLM_MASK    (0x3FU  << 0)
#define RCC_PLLCFGR_PLLN_MASK    (0x1FFU << 6)
#define RCC_PLLCFGR_PLLP_MASK    (0x3U   << 16)
#define RCC_PLLCFGR_PLLSRC_MASK  (1U     << 22)

#define RCC_PLLCFGR_PLLM_8       (8U     << 0)  /* 16 MHz / 8 = 2 MHz VCO in */
#define RCC_PLLCFGR_PLLN_180     (180U   << 6)  /* 2 MHz * 180 = 360 MHz VCO out */
#define RCC_PLLCFGR_PLLP_DIV2    (0U     << 16) /* 0b00 encodes /2 -> 180 MHz */
#define RCC_PLLCFGR_PLLSRC_HSI   (0U     << 22) /* 0 = HSI (16 MHz) */

/* RCC_CFGR bitfields */
#define RCC_CFGR_SW_MASK         (0x3U << 0)
#define RCC_CFGR_SW_PLL          (0x2U << 0)
#define RCC_CFGR_SWS_MASK        (0x3U << 2)
#define RCC_CFGR_SWS_PLL         (0x2U << 2)

#define RCC_CFGR_HPRE_MASK       (0xFU << 4)
#define RCC_CFGR_HPRE_DIV1       (0x0U << 4)    /* HCLK  = 180 MHz */

#define RCC_CFGR_PPRE1_MASK      (0x7U << 10)
#define RCC_CFGR_PPRE1_DIV4      (0x5U << 10)   /* PCLK1 = 45 MHz (max 45 MHz) */

#define RCC_CFGR_PPRE2_MASK      (0x7U << 13)
#define RCC_CFGR_PPRE2_DIV2      (0x4U << 13)   /* PCLK2 = 90 MHz (max 90 MHz) */

/* FLASH_ACR bitfields */
#define FLASH_ACR_LATENCY_MASK   (0xFU << 0)
#define FLASH_ACR_LATENCY_5WS    (0x5U << 0)    /* 5 wait states for 180 MHz @ 3.3V */
#define FLASH_ACR_PRFTEN         (1U   << 8)    /* Instruction prefetch enable */
#define FLASH_ACR_ARTEN          (1U   << 9)    /* ART Accelerator enable */

void clock_init(void)
{
    uint32_t reg;
    
    /* 0. Ensure HSI (16 MHz) is enabled and stable */
    RCC_CR |= RCC_CR_HSION;
    while ((RCC_CR & RCC_CR_HSIRDY) == 0U)
    {
    }
    
    /* 1. Configure Main PLL while it is still OFF (preserve PLLQ/PLLR & reserved bits) */
    reg = RCC_PLLCFGR;
    reg &= ~(RCC_PLLCFGR_PLLM_MASK |
             RCC_PLLCFGR_PLLN_MASK |
             RCC_PLLCFGR_PLLP_MASK |
             RCC_PLLCFGR_PLLSRC_MASK);
    reg |= (RCC_PLLCFGR_PLLM_8 |
            RCC_PLLCFGR_PLLN_180 |
            RCC_PLLCFGR_PLLP_DIV2 |
            RCC_PLLCFGR_PLLSRC_HSI);
    RCC_PLLCFGR = reg;
    
    /* 2. Enable Main PLL and wait for VCO lock (VOS defaults to Scale 1 out of reset) */
    RCC_CR |= RCC_CR_PLLON;
    while ((RCC_CR & RCC_CR_PLLRDY) == 0U)
    {
    }
    
    /* 3. Increase Flash wait states BEFORE raising SYSCLK, then read back to verify */
    reg = FLASH_ACR;
    reg &= ~FLASH_ACR_LATENCY_MASK;
    reg |= (FLASH_ACR_LATENCY_5WS | FLASH_ACR_PRFTEN | FLASH_ACR_ARTEN);
    FLASH_ACR = reg;
    
    while ((FLASH_ACR & FLASH_ACR_LATENCY_MASK) != FLASH_ACR_LATENCY_5WS)
    {
    }
    
    /* 4. Set AHB/APB1/APB2 prescalers BEFORE switching so APB buses never overclock */
    reg = RCC_CFGR;
    reg &= ~(RCC_CFGR_HPRE_MASK | RCC_CFGR_PPRE1_MASK | RCC_CFGR_PPRE2_MASK);
    reg |= (RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2);
    RCC_CFGR = reg;
    
    /* 5. Switch SYSCLK to Main PLL and wait for hardware confirmation */
    reg = RCC_CFGR;
    reg &= ~RCC_CFGR_SW_MASK;
    reg |= RCC_CFGR_SW_PLL;
    RCC_CFGR = reg;
    
    while ((RCC_CFGR & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_PLL)
    {
    }
}
