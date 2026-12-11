#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>

#define SYSCLK_HZ   (180000000U)
#define HCLK_HZ     (180000000U)
#define PCLK1_HZ    (45000000U)
#define PCLK2_HZ    (90000000U)

void clock_init(void);

#endif /* CLOCK_H */
