#include "clock.h"
#include "stm32f767.h"

void clock_init(void)
{
    uint32_t reg;
    
    /* 0. Ensure HSI (16 MHz) is enabled and stable */
    RCC_CR |= RCC_CR_HSION;
    while ((RCC_CR & RCC_CR_HSIRDY) == 0U)
    {
    }
    
    /* 1. Configure Main PLL while OFF (preserve PLLQ/PLLR and reserved bits) */
    reg = RCC_PLLCFGR;
    reg &= ~(RCC_PLLCFGR_PLLM_MASK |
             RCC_PLLCFGR_PLLN_MASK |
             RCC_PLLCFGR_PLLP_MASK |
             RCC_PLLCFGR_PLLSRC_MASK);
    reg |= (PLL_M << RCC_PLLCFGR_PLLM_POS) |
    (PLL_N << RCC_PLLCFGR_PLLN_POS) |
    (((PLL_P / 2U) - 1U) << RCC_PLLCFGR_PLLP_POS) |
    (RCC_PLLSRC_HSI << RCC_PLLCFGR_PLLSRC_POS);
    RCC_PLLCFGR = reg;
    
    /* 2. Enable Main PLL and wait for VCO lock */
    RCC_CR |= RCC_CR_PLLON;
    while ((RCC_CR & RCC_CR_PLLRDY) == 0U)
    {
    }
    
    /* 3. Set Flash wait states BEFORE raising SYSCLK, then read back */
    reg = FLASH_ACR;
    reg &= ~FLASH_ACR_LATENCY_MASK;
    reg |= (FLASH_WAIT_STATES << FLASH_ACR_LATENCY_POS) |
        FLASH_ACR_PRFTEN |
        FLASH_ACR_ARTEN;
    FLASH_ACR = reg;
    
    while ((FLASH_ACR & FLASH_ACR_LATENCY_MASK) !=
           (FLASH_WAIT_STATES << FLASH_ACR_LATENCY_POS))
    {
    }
    
    /* 4. Set AHB/APB1/APB2 prescalers BEFORE switching SYSCLK */
    reg = RCC_CFGR;
    reg &= ~(RCC_CFGR_HPRE_MASK | RCC_CFGR_PPRE1_MASK | RCC_CFGR_PPRE2_MASK);
    reg |= (RCC_AHB_PRESC_BITS(AHB_DIV)  << RCC_CFGR_HPRE_POS) |
    (RCC_APB_PRESC_BITS(APB1_DIV) << RCC_CFGR_PPRE1_POS) |
    (RCC_APB_PRESC_BITS(APB2_DIV) << RCC_CFGR_PPRE2_POS);
    RCC_CFGR = reg;
    
    /* 5. Switch SYSCLK to Main PLL and wait for hardware confirmation */
    reg = RCC_CFGR;
    reg &= ~RCC_CFGR_SW_MASK;
    reg |= (RCC_SW_PLL << RCC_CFGR_SW_POS);
    RCC_CFGR = reg;
    
    while ((RCC_CFGR & RCC_CFGR_SWS_MASK) != (RCC_SW_PLL << RCC_CFGR_SWS_POS))
    {
    }
}
