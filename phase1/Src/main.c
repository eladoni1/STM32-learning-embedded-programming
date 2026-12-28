/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Elad Shechter <eladshechter1997@gmail.com>
 * @brief          : Making LED 2 go HIGH & LOW via GPIO pin
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */


/* What did we have to read to get here ?
 *
 * 1) Checking what LED2 is connected to, PA5 or GPIO-A, pin 5 - Section 7.6 inside ```./docs/STM32_NUCLEO_User_Manual.pdf```
 * 2) Looking for GPIOA, which is in AHB1 (Advanced High-performance Bus) - Section 2.2.2 inside ```./docs/STM32F446xx_Advanced_Reference_Manual.pdf```
 * 3) Now we need to know about GPIOA (a) how to activate - Section 6.3.10 inside ```./docs/STM32F446xx_Advanced_Reference_Manual.pdf```
 * 4) And (b) how to change it to OUTPUT, or (c) set it HIGH or LOW - Section 7.4.1 and 7.4.7 respectively ```./docs/STM32F446xx_Advanced_Reference_Manual.pdf```
 */



#include "stm32f4xx.h"

#define PORT_NUM 5

#define DELAY_LOOPS  200000U



static void delay(volatile uint32_t loops)
{
    while (loops > 0U)
    {
        loops--;
    }
}


int main() {

	// Turn on GPIOA's clock
	// Bit 0 GPIOAEN
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // Just activate that GPIOA, or it's mandatory clock.

	// Why DSB is needed, and why ISB is not ? DSB reminder is 'wait until all memory writes are done', while ISB is 'delete the pre-fetched instructions, fetch them again from cache or memory.
	// DSB is needed - because we needed to wait for the RCC write. we can write to GPIO all we want - but it wont do a think until the clock is on as well. only then the GPIO would operate normally.
	// ISB is NOT needed - we didn't change the CPU itself (altered it's abilities by enabling a co-processor), so the instructions it already fetched are still right.
	__DSB();
	// __ISB();

	// Bit 10 & 11. bit 10 needs to be ON and bit 11 needs to be OFF
	// MODER - changing modes of GPIO
	GPIOA->MODER |= 1 << 10;
	GPIOA->MODER &= ~(1 << 11);


	while (true) {
		// BSRR - BIT SET RESET REGISTER
		GPIOA->BSRR |= 1 << PORT_NUM;
		delay(DELAY_LOOPS);
		GPIOA->BSRR |= 1 << (PORT_NUM + 16);
		delay(DELAY_LOOPS);
	}

	return 0;
}
