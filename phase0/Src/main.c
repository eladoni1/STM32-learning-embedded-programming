/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Elad Shechter ft. Claude
 * @brief          : Activating FPU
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



#include "stm32f4xx.h"

int main(void)
{
    SCB->CPACR |= (3UL << (10 * 2))    /* CP10: full access */
                | (3UL << (11 * 2));   /* CP11: full access */


    /* Acts as a special kind of Data Memory Barrier.
     * It completes when all explicit memory accesses before this instruction complete.
     *
     * We need this call. The CPU might move on (instruction wise) before the (volatile) write to CPACR.
     * */
    __DSB();


    /* Instruction Synchronization Barrier flushes the pipeline in the processor,
     * so that all instructions following the ISB are fetched from cache or memory,
     * after the instruction has been completed.
     *
     * CPU is pre-fetching instructions, and it did so when the FPU (one of the co-processors) was still off (bits were 0).
     * So, to make further instructions use FPU, we should THROW the previous instructions. load them again.
     * Why is it important as the CPACR already wrote the FPU? answer is that there is a 3 stage pipeline to insert instructions in
     * the Cortex M4 - fetch, decode, execute. So it's like a moving window - current instruction is in the 'execute' stage.
     * next instruction is in the 'decode' stage. and the one after the next is in the fetch.
     *
     * The writing itself to CPACR (STR - assembly cmd) is in execute stage. DSB is on the decode. and VMOV (instruction of FPU) is in the fetch.
     *
     * Then DSB is on execute, and VMOV is decode - during the decode it will check the state of CPACR and will route / tag
     * the instruction as undefined / illegal instead of routing to FPUs.
     *
     * When the illegal instruction will move into the Execute phase - it will crash (Usage Fault)
     *
     */
    __ISB();

    for (;;)
    {
    }
}
