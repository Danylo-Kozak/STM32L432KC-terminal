#include "adc_control.h"

void adc_command(uint32_t argc, char** args);
void adc_command_value(uint32_t argc, char** args);

extern ADC_HandleTypeDef AdcHandle;

TerminalCommand adcCommand = {
    "adc",
    adc_command,
    NULL
};

void add_adc_command() {
    add_terminal_command(&adcCommand);
}

void adc_command(uint32_t argc, char** args)
{
    if(argc < 1) {
        printf("No command\r\n");
        return;
    }
    if(strcmp(args[0], "value") == 0) {
        adc_command_value(argc - 1, args + 1);
    }
    else {
        printf("Wrong command\r\n");
    }
}

void adc_command_value(uint32_t argc, char** args)
{
    uint32_t repeat = 1;
    if(argc > 0) {
        char *endptr;
        repeat = (uint32_t)strtol(args[0], &endptr, 10);
        if(endptr == args[0] || *endptr != '\0') {
            printf("Wrong value");
            return;
        }
    }

    HAL_ADC_Start(&AdcHandle);

    uint32_t adc_value;
    for(uint32_t i = 0; i < repeat; i++) {
        HAL_ADC_PollForConversion(&AdcHandle, 1000000);
        adc_value = HAL_ADC_GetValue(&AdcHandle);
        printf("%u\r\n", adc_value);
    }

    HAL_ADC_Stop(&AdcHandle);
}