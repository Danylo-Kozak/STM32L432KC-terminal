#include "accel.h"

void format_data(uint8_t* inData, int16_t* outData);
void convert_data_to_g(int16_t* inData, float* outData);
void accelerometer_command(uint32_t argc, char** args);
void accelerometer_command_value(uint32_t argc, char** args);
void accelerometer_init_command(uint32_t argc, char** args);

extern SPI_HandleTypeDef SpiHandle;

TerminalCommand accelerometerCommand = {
    "accel",
    accelerometer_command,
    NULL
};

void add_accelerometer_command() {
    add_terminal_command(&accelerometerCommand);
}

void accelerometer_command(uint32_t argc, char** args)
{
    if(argc < 1) {
        printf("No command\r\n");
        return;
    }
    if(strcmp(args[0], "init") == 0) {
        accelerometer_init_command(argc - 1, args + 1);
    }
    else if(strcmp(args[0], "value") == 0) {
        accelerometer_command_value(argc - 1, args + 1);
    }
    else {
        printf("Wrong command\r\n");
    }
}

void accelerometer_command_value(uint32_t argc, char** args)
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

    for(uint32_t i = 0; i < repeat; i++) {
        uint8_t accelerationData[6];
        int16_t formattedData[3];
        float dataInG[3];
        accelerometer_read(0x32, accelerationData, 6);
        format_data(accelerationData, formattedData);
        convert_data_to_g(formattedData, dataInG);
        printf("X=[%f] Y=[%f] Z=[%f]\r\n", dataInG[0], dataInG[1], dataInG[2]);
    }
}

void accelerometer_init_command(uint32_t argc, char** args) 
{
    if(argc != 0) {
        printf("Excessive arguments\r\n");
        return;
    }
    accelerometer_init();
    printf("Accelerometer initialized\r\n");
}

void accelerometer_init()
{
    HAL_SPI_DeInit(&SpiHandle);
    SpiHandle.Init.CLKPhase  = SPI_PHASE_2EDGE;
    SpiHandle.Init.CLKPolarity = SPI_POLARITY_HIGH;
    HAL_SPI_Init(&SpiHandle);
    
    //Full res, left-justified, 16g
    accelerometer_write(0x31, 0b00001111);

    //Z axis offset
    accelerometer_write(0x20, 0b11110010);

    //3200 hz output
    accelerometer_write(0x2C, 0b00001111);

    //Measure mode
    accelerometer_write(0x2D, 0b00001000);
}

void accelerometer_read(uint8_t address, uint8_t *data, size_t len)
{
    uint8_t message = 0b11000000 | address;
	HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit (&SpiHandle, &message, 1, 100);
	HAL_SPI_Receive (&SpiHandle, data, len, 100);
	HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void accelerometer_write(uint8_t address, uint8_t data)
{
    uint8_t message[2];
    message[0] = 0b01000000 | address;
    message[1] = data;
	HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit (&SpiHandle, message, 2, 100);
	HAL_GPIO_WritePin (GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void format_data(uint8_t * inData, int16_t * outData)
{
    for(uint8_t i = 0; i < 3; i++)
    {
        outData[i] = 0;
        outData[i] |= (inData[i * 2]);
        outData[i] |= (inData[i * 2 + 1] << 8);
        outData[i] /= 16;
    }
}

void convert_data_to_g(int16_t * inData, float * outData)
{
    for(uint8_t i = 0; i < 3; i++) 
    {
        outData[i] = (float) inData[i] / 128;
    }
}