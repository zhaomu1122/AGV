#ifndef DELAY_H
#define DELAY_H

#include "stm32g4xx.h"
//#include "system_stm32g4xx.h"

void delay_init(void);
void delay_ms(uint16_t nms);
void delay_us(uint32_t nus);

#endif  // DELAY_H