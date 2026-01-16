#include "eeprom.h"

extern I2C_HandleTypeDef I2cHandle;

void eeprom_command(uint32_t argc, char** args);
void eeprom_read_command(uint32_t argc, char** args);
void eeprom_write_command(uint32_t argc, char** args);

void eeprom_read(uint32_t address, uint8_t * data, uint32_t len);
void eeprom_write(uint32_t address, uint8_t * data, uint32_t len);

TerminalCommand eepromCommand = {
    "eeprom",
    eeprom_command,
    NULL
};

void add_eeprom_command() {
    add_terminal_command(&eepromCommand);
}

void eeprom_command(uint32_t argc, char** args) {
    if(argc < 1) {
        printf("No command\r\n");
        return;
    }

    if(strcmp(args[0], "read") == 0) {
        eeprom_read_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "write") == 0) {
        eeprom_write_command(argc - 1, args + 1);
    }
    else {
        printf("Wrong command\r\n");
    }
}

void eeprom_read_command(uint32_t argc, char** args) {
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
    eeprom_read(address, data, length);
    for(uint16_t i = 0; i < length; i++)
    {
        printf("%c", (char)data[i]);
    }
    printf("\r\n");
}

void eeprom_write_command(uint32_t argc, char** args) {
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
    eeprom_write(address, (uint8_t*)data, strlen(data));
    printf("Written %d bytes\r\n", strlen(data));
}

void eeprom_read(uint32_t address, uint8_t * data, uint32_t len) {
    HAL_I2C_Mem_Read(&I2cHandle, 0b10100000, address, 2, data, len, 1000);
}

void eeprom_write(uint32_t address, uint8_t * data, uint32_t len) {
    HAL_I2C_Mem_Write(&I2cHandle, 0b10100000, address, 2, data, len, 1000);
}