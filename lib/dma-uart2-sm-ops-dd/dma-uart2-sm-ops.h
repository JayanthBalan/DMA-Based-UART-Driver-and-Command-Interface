
#ifndef DMA_OPS_H
#define DMA_OPS_H

#include <stdint.h>
#include "stm32f4xx.h"

uint8_t __attribute__((no_instrument_function)) dma_uart2_sm_transfer_norm_m2p(void *mem_addr, uint32_t size);
void __attribute__((no_instrument_function)) dma_uart2_sm_abort_transfer(void);

#endif
