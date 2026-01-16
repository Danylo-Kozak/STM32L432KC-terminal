#include "led_control.h"

extern TIM_HandleTypeDef TimHandle;

void led_set_command(uint32_t argc, char** args);
void led_command(uint32_t argc, char** args);
void led_on_command(uint32_t argc, char** args);
void led_off_command(uint32_t argc, char** args);

TerminalCommand ledCommand = {
    "led",
    led_command,
    NULL
};

void add_led_command() {
    add_terminal_command(&ledCommand);
}

void led_command(uint32_t argc, char** args)
{
    if(argc < 1) {
        printf("No command\r\n");
        return;
    }

    if(strcmp(args[0], "set") == 0) {
        led_set_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "on") == 0) {
        led_on_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "off") == 0) {
        led_off_command(argc - 1, args + 1);
    }
    else {
        printf("Wrong command\r\n");
    }
}

void led_on_command(uint32_t argc, char** args)
{
    led_on();
    printf("Led turned on\r\n");
}

void led_off_command(uint32_t argc, char** args)
{
    led_off();
    printf("Led turned off\r\n");
}

void led_set_command(uint32_t argc, char** args)
{
    if(argc != 1) {
        printf("Wrong argument count\r\n");
        return;
    }

    char *endptr;
    uint32_t brightness = (uint32_t)strtol(args[0], &endptr, 10);
    if(endptr == args[0] || *endptr != '\0' || brightness > 100) {
        printf("Brightness must be a number [0-100]\r\n");
        return;
    }

    uint32_t pulse = PERIOD * ((float)brightness / 100);
    led_set_brightness(pulse);
    printf("Led brighness set to %u%%\r\n", brightness);
}

void led_set_brightness(uint32_t pulse)
{
    if(pulse > PERIOD) {
        pulse = PERIOD;
    }
    __HAL_TIM_SET_COMPARE(&TimHandle, TIM_CHANNEL_2, pulse);
}

void led_on()
{
    HAL_TIM_PWM_Start(&TimHandle, TIM_CHANNEL_2);
}

void led_off()
{
    HAL_TIM_PWM_Stop(&TimHandle, TIM_CHANNEL_2);
}