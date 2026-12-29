#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "stm32f411xe.h"
#include "stm32f4xx.h"
#include "stm32f4xx_ll_dma.h"
#include "stm32f4xx_ll_usart.h"

#include "logging.h"

SemaphoreHandle_t logMutex;

static struct LoggerStruct logger;

void initialise_logging(){
    logger.read = 0;
    logger.write = 0;
    logger.dma_len = 0;
    memset(logger.buf, '\0', LOG_BUF_SIZE);
    logMutex = xSemaphoreCreateMutex();

    // MX_DMA_Init() and MX_USART1_UART_Init() must run before this
    LL_DMA_EnableIT_TC(DMA2, LL_DMA_STREAM_7);
    LL_USART_EnableDMAReq_TX(USART1);
}

// read and write count up freely and are only masked when indexing buf,
// so a full buffer (length == LOG_BUF_SIZE) is distinct from an empty one
uint32_t get_log_buffer_length(){
    return logger.write - logger.read;
}

// Queues a whole message, or drops it and returns ERROR if it does not fit.
ErrorStatus log_message(LOGLEVEL log_lvl, char *msg){

    static const char *const log_texts[] = {"INFO", "WARNING"};

    if(log_lvl == CRITICAL){
        LL_USART_DisableDMAReq_TX(USART1);
        
        while(*msg){
            while (!LL_USART_IsActiveFlag_TXE(USART1));
            LL_USART_TransmitData8(USART1, (uint8_t)*msg++);    
        }

        while(!LL_USART_IsActiveFlag_TC(USART1));
        LL_USART_EnableDMAReq_TX(USART1);
        return SUCCESS;
    }
    char log_msg[LOG_BUF_SIZE + 1];

    int len = snprintf(log_msg, sizeof(log_msg), "%s: %s\r\n", log_texts[log_lvl], msg);
    if (len < 0 || (uint32_t)len > LOG_BUF_SIZE - get_log_buffer_length()) { return ERROR; }

    for (uint32_t i = 0; i < (uint32_t)len; i++) {
        logger.buf[(logger.write + i) & (LOG_BUF_SIZE - 1)] = log_msg[i];
    }
    __DMB(); // data must be in buf before the DMA interrupt can see the new write index
    logger.write += (uint32_t)len;

    print_log_message();

    return SUCCESS;
}

// Starts a transfer if the DMA is idle. Called from the main loop and the DMA interrupt.
void print_log_message(){

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (logger.dma_len == 0 && logger.write != logger.read) {
        uint32_t start = logger.read & (LOG_BUF_SIZE - 1);
        uint32_t len = get_log_buffer_length();

        // Stop at the end of buf; the interrupt sends the wrapped part next
        if (len > LOG_BUF_SIZE - start) { len = LOG_BUF_SIZE - start; }
        logger.dma_len = len;

        // The stream will not start while old event flags are set
        LL_DMA_ClearFlag_TC7(DMA2);
        LL_DMA_ClearFlag_HT7(DMA2);
        LL_DMA_ClearFlag_TE7(DMA2);
        LL_DMA_ClearFlag_DME7(DMA2);
        LL_DMA_ClearFlag_FE7(DMA2);

        LL_DMA_SetMemoryAddress(DMA2, LL_DMA_STREAM_7, (uint32_t)&logger.buf[start]);
        LL_DMA_SetPeriphAddress(DMA2, LL_DMA_STREAM_7, LL_USART_DMA_GetRegAddr(USART1));
        LL_DMA_SetDataLength(DMA2, LL_DMA_STREAM_7, len);
        LL_DMA_EnableStream(DMA2, LL_DMA_STREAM_7);
    }

    __set_PRIMASK(primask);
}

struct LoggerStruct *get_logger_instance(){
    return &logger;
}

void set_logger_readIdx(uint32_t idx){
    logger.read = idx;
}