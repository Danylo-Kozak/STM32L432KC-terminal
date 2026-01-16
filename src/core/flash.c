#include "flash.h"

void flash_command(uint32_t argc, char** args);
void flash_read_id_command(uint32_t argc, char** arg);
void flash_read_command(uint32_t argc, char** args);
void flash_write_command(uint32_t argc, char** args);
void flash_init_command(uint32_t argc, char** arg);
void flash_read_id(uint8_t * manufacturerId, uint8_t * deviceId);
void flash_write_enable();
void flash_read_data(uint32_t address, uint8_t * data, uint8_t length);
void flash_write_data(uint32_t address, uint8_t * data, uint8_t length);
void flash_sector_erase(uint32_t address);

extern SPI_HandleTypeDef SpiHandle;

TerminalCommand flashCommand = {
    "flash",
    flash_command,
    NULL
};

void add_flash_command() {
    add_terminal_command(&flashCommand);
}

void flash_command(uint32_t argc, char** args) {
    if(argc < 1) {
        printf("No command\r\n");
        return;
    }

    if(strcmp(args[0], "read") == 0) {
        flash_read_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "write") == 0) {
        flash_write_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "id") == 0) {
        flash_read_id_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "init") == 0) {
        flash_init_command(argc - 1, args + 1);
    }
    else {
        printf("Wrong command\r\n");
    }
}

void flash_init_command(uint32_t argc, char** arg)
{
    HAL_SPI_DeInit(&SpiHandle);
    SpiHandle.Init.CLKPhase = SPI_PHASE_1EDGE;
    SpiHandle.Init.CLKPolarity = SPI_POLARITY_LOW;
    HAL_SPI_Init(&SpiHandle);
    printf("FLASH memory initialized\r\n");
}

void flash_read_id_command(uint32_t argc, char** arg)
{
    uint8_t manId;
    uint8_t devId;
    flash_read_id(&manId, &devId);
    printf("Manufacturer id: %X, Device id: %X\r\n", manId, devId);
}

void flash_read_command(uint32_t argc, char** args)
{
    if(argc != 2) {
        printf("Wrong argument count\r\n");
        return;
    }

    char *endptr;
    uint32_t address = (uint32_t)strtol(args[0], &endptr, 10);
    if(endptr == args[0] || *endptr != '\0') {
        printf("Wrong address");
        return;
    }

    uint32_t length = (uint32_t)strtol(args[1], &endptr, 10);
    if(endptr == args[0] || *endptr != '\0') {
        printf("Wrong data length");
        return;
    }

    uint8_t data[512];
    flash_read_data(address, data, length);
    for(uint16_t i = 0; i < length; i++)
    {
        printf("%c", (char)data[i]);
    }
    printf("\r\n");
}

void flash_write_command(uint32_t argc, char** args)
{
    if(argc != 2) {
        printf("Wrong argument count\r\n");
        return;
    }

    char *endptr;
    uint32_t address = (uint32_t)strtol(args[0], &endptr, 10);
    if(endptr == args[0] || *endptr != '\0') {
        printf("Wrong address");
        return;
    }
    char data[512];
    strcpy(data, args[1]);
    flash_write_enable();
    flash_sector_erase(address);
    HAL_Delay(100);
    flash_write_enable();
    flash_write_data(address, (uint8_t*)data, strlen(data));
    printf("Written %d bytes\r\n", strlen(data));
}

void flash_read_id(uint8_t * manufacturerId, uint8_t * deviceId)
{
    uint8_t command = 0x90;
    uint8_t dummy = 0x00;
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit (&SpiHandle, &command, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &dummy, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &dummy, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &dummy, 1, 100);
	HAL_SPI_Receive (&SpiHandle, manufacturerId, 1, 100);
    HAL_SPI_Receive (&SpiHandle, deviceId, 1, 100);
	HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void flash_write_enable()
{
    uint8_t command = 0x06;
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit (&SpiHandle, &command, 1, 100);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void flash_read_data(uint32_t address, uint8_t * data, uint8_t length)
{
    uint8_t command = 0x03;
    uint8_t address_byte_3 = (uint8_t) (address && 0xFF);
    uint8_t address_byte_2 = (uint8_t) ((address >> 8) && 0xFF);
    uint8_t address_byte_1 = (uint8_t) ((address >> 16) && 0xFF);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit (&SpiHandle, &command, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_1, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_2, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_3, 1, 100);
    HAL_SPI_Receive (&SpiHandle, data, length, 100);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void flash_write_data(uint32_t address, uint8_t * data, uint8_t length)
{
    uint8_t command = 0x02;
    uint8_t address_byte_3 = (uint8_t) (address && 0xFF);
    uint8_t address_byte_2 = (uint8_t) ((address >> 8) && 0xFF);
    uint8_t address_byte_1 = (uint8_t) ((address >> 16) && 0xFF);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit (&SpiHandle, &command, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_1, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_2, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_3, 1, 100);
    HAL_SPI_Transmit(&SpiHandle, data, length, 100);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void flash_sector_erase(uint32_t address)
{
    uint8_t command = 0x20;
    uint8_t address_byte_3 = (uint8_t) (address && 0xFF);
    uint8_t address_byte_2 = (uint8_t) ((address >> 8) && 0xFF);
    uint8_t address_byte_1 = (uint8_t) ((address >> 16) && 0xFF);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit (&SpiHandle, &command, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_1, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_2, 1, 100);
    HAL_SPI_Transmit (&SpiHandle, &address_byte_3, 1, 100);
    HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}


