#ifndef LED_CONTROL
#define LED_CONTROL

#include "main.h"

void add_led_command();

void led_set_brightness(uint32_t brightness);
void led_on();
void led_off();

#endif