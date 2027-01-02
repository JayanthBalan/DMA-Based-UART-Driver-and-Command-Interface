
#include "dma-ops.h"

#define PASS 0U
#define FAIL 1U

#define UART2_RX_STREAM DMA1_Stream5
#define UART2_RX_CHANNEL 4U
#define UART2_TX_STREAM DMA1_Stream6
#define UART2_TX_CHANNEL 4U

static inline uint8_t __attribute__((no_instrument_function)) uart2_is_busy(void);

void dma_uart2_sm_abort_transfer(void) {
    UART2_TX_STREAM->CR &= ~DMA_SxCR_EN;
    while((UART2_TX_STREAM->CR & DMA_SxCR_EN) != 0U);

    return;
}

uint8_t dma_uart2_sm_transfer_norm_m2p(void *mem_addr, uint32_t size) {
    if(uart2_is_busy() != 0U) {
        return FAIL;
    }

    RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;

    DMA1->HIFCR = DMA_HIFCR_CFEIF6 | DMA_HIFCR_CDMEIF6 | DMA_HIFCR_CTEIF6 | DMA_HIFCR_CHTIF6 | DMA_HIFCR_CTCIF6;
    USART2->CR3 |= USART2_CR3_DMAT;

    UART2_TX_STREAM->FCR = 0U;
    UART2_TX_STREAM->CR = 0U;
    UART2_TX_STREAM->CR |= (UART2_TX_CHANNEL << DMA_SxCR_CHSEL_Pos) | (2U << DMA_SxCR_PL_Pos) | (1U << DMA_SxCR_MINC_Pos) | (1U << DMA_SxCR_DIR_Pos);
    
    UART2_TX_STREAM->NDTR = size;
    UART2_TX_STREAM->PAR = (uint32_t)(&USART2->DR);
    UART2_TX_STREAM->M0AR = (uint32_t)mem_addr;

    UART2_TX_STREAM->CR |= DMA_SxCR_EN;

    return PASS;
}

static inline uint8_t __attribute__((no_instrument_function)) uart2_is_busy(void) {
    return ((uint8_t)(UART2_TX_STREAM->CR & DMA_SxCR_EN));
}
