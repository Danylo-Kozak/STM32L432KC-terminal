#include "main.h"

int main(void)
{
    board_init();
    add_eeprom_command();
    add_accelerometer_command();
    add_flash_command();
    add_led_command();
    add_adc_command();

    while (1)
    {
        run_terminal();
    }
    
}   
