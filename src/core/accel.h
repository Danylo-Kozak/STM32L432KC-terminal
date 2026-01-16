#ifndef SPI_ACCEL_DRIVER
#define SPI_ACCEL_DRIVER

#include "main.h"

void accelerometer_read(uint8_t address, uint8_t* data, size_t len);
void accelerometer_write(uint8_t address, uint8_t data);

void accelerometer_init();
void add_accelerometer_command();

#endif