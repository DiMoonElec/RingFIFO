#include <stdint.h>
#include "RingFIFO/public-api.h"

#define FIFO_BUFFER_SIZE 128

static uint8_t buffer[FIFO_BUFFER_SIZE];
static RingBuff_t myFifo;

void main(void)
{
    // Инициализация кольцевого буфера
    RingBuffInit(&myFifo, buffer, FIFO_BUFFER_SIZE);
    
    // Запись данных
    RingBuffPut(&myFifo, 1);
    RingBuffPut(&myFifo, 2);
    RingBuffPut(&myFifo, 3);
    
    // Количество элементов
    uint16_t count = RingBuffNumOfItems(&myFifo);
    
    // Чтение данных
    uint8_t c1 = (uint8_t)RingBuffGet(&myFifo);
    uint8_t c2 = (uint8_t)RingBuffGet(&myFifo);
    uint8_t c3 = (uint8_t)RingBuffGet(&myFifo);
    
    for(;;)
    {
        // Здесь можно дальше работать с буфером
    }
}
