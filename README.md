# RingFIFO

Простая реализация кольцевого буфера (FIFO) на языке C.  
Подходит для использования в микроконтроллерах и встраиваемых системах, где нужна лёгкая и эффективная организация кольцевого буфера.

Автор: **Sivokon Dmitriy aka DiMoon Electronics**  
Лицензия **BSD 2-Clause License**

## 📂 Структура репозитория

```include/RingFIFO/public-api.h``` - Заголовочный файл с описанием API  
```src/RingFIFO.c``` - Реализация кольцевого буфера  
```examples/main.c``` - Пример использования  

## 🔧 API

Библиотека предоставляет следующие функции:

```c
// Инициализация буфера
void RingBuffInit(RingBuff_t *buff, uint8_t *Mem, uint16_t Len);

// Добавление элемента в буфер
void RingBuffPut(RingBuff_t *buff, uint8_t val);

// Извлечение элемента из буфера
// Возвращает -1, если буфер пуст
int16_t RingBuffGet(RingBuff_t *buff);

// Получение количества элементов в буфере
uint16_t RingBuffNumOfItems(RingBuff_t *buff);

// Получение количества свободных ячеек в буфере
uint16_t RingBuffNumOfFreeItems(RingBuff_t *buff);

// Очистка буфера
void RingBuffClear(RingBuff_t *buff);
```

Структура ```RingBuff_t```:
```c
typedef struct {
    uint16_t Head;        // Индекс "головы"
    uint16_t NumOfItems;  // Количество элементов в буфере
    uint16_t Len;         // Общая длина буфера
    uint8_t *Buff;        // Указатель на массив данных
} RingBuff_t;
```

## 🚀 Пример использования

В проект необходимо подключить папку ```include``` данного репозитория. Например, если библиотека лежит в папке ```external/RingFIFO```, то к проекту необходимо подключить папку ```external/RingFIFO/include```

Файл: ```examples/main.c```

```c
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
```
