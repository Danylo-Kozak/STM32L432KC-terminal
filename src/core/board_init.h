#ifndef BOARD_INIT
#define BOARD_INIT

#include "main.h"

#define PERIOD      665
#define PRESCALER   4
#define BAUD_RATE   115200

typedef struct {
    GPIO_TypeDef *port;
    GPIO_InitTypeDef pin;
} pinConfiguration;

void board_init();

#endif