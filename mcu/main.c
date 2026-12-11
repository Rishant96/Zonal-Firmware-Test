#include <stdint.h>

volatile uint32_t g_target_rpm = 500U;
volatile uint32_t g_fault_count = 0U;

int main(void)
{
    for (;;)
    {
        g_target_rpm += 1U;
        g_fault_count += 1U;
    }
    
    return 0;
}
