#ifndef _HAL_INFRARED_H
#define _HAL_INFRARED_H
#include "stdbool.h"

#define Infrared_GPIO_CLK    	   RCC_APB2Periph_GPIOB
#define Infrared_GPIO_Port         GPIOB
#define Infrared_Pin               GPIO_PIN_7
#define Infrared_EXTI_LineX        EXTI_Line7

void irInit(void);
bool irHandle(void);

#endif /*_HAL_INFRARED_H*/


