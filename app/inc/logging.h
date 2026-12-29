#ifndef LOGGING_H_
#define LOGGING_H_

#include <stdint.h>

#include "stm32f4xx.h"

#include "FreeRTOS.h"
#include "semphr.h"

#ifndef LOG_BUF_SIZE
#define LOG_BUF_SIZE 128
#elif LOG_BUF_SIZE <= 0 || (LOG_BUF_SIZE & (LOG_BUF_SIZE - 1)) != 0
#error "LOG_BUF_SIZE must be a power of 2"
#endif

typedef enum {INFO, WARNING, CRITICAL} LOGLEVEL;

struct LoggerStruct{
    char buf[LOG_BUF_SIZE];
    volatile uint32_t read;
    volatile uint32_t write;
    volatile uint32_t dma_len;
};

extern SemaphoreHandle_t logMutex;

void initialise_logging();
ErrorStatus log_message(LOGLEVEL log_lvl, char *msg);
void print_log_message();
struct LoggerStruct *get_logger_instance();
void set_logger_readIdx(uint32_t idx);

#endif // LOGGING_H_