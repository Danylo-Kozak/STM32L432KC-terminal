#include "board_init.h"

static void init_pins(pinConfiguration * pins, uint32_t pinCount);
static void SystemClock_Config(void);
static void enable_clocks();
static void tim_init();
static void uart_init();
static void i2c_init();
static void spi_init();
static void adc_init();

static pinConfiguration pins[] =
{
    //LED
    {GPIOB, {GPIO_PIN_3, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF1_TIM2}},

    //UART
    {GPIOA, {GPIO_PIN_2, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF7_USART2}},
    {GPIOA, {GPIO_PIN_15, GPIO_MODE_AF_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF3_USART2}},

    //I2C
    {GPIOA, {GPIO_PIN_9, GPIO_MODE_AF_OD, GPIO_NOPULL, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF4_I2C1}}, //SCL, D1
    {GPIOA, {GPIO_PIN_10, GPIO_MODE_AF_OD, GPIO_NOPULL, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF4_I2C1}}, //SDA, D0
    
    //SPI
    {GPIOA, {GPIO_PIN_4, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH}},             //NSS, A3
    {GPIOA, {GPIO_PIN_5, GPIO_MODE_AF_PP, GPIO_PULLDOWN, GPIO_SPEED_FREQ_HIGH, GPIO_AF5_SPI1}},  //SCK, A4
    {GPIOA, {GPIO_PIN_6, GPIO_MODE_AF_PP, GPIO_PULLDOWN, GPIO_SPEED_FREQ_HIGH, GPIO_AF5_SPI1}}, //MISO, A5
    {GPIOA, {GPIO_PIN_7, GPIO_MODE_AF_PP, GPIO_PULLDOWN, GPIO_SPEED_FREQ_HIGH, GPIO_AF5_SPI1}},  //MOSI, A6
    
    //ADC
    {GPIOA, {GPIO_PIN_1, GPIO_MODE_ANALOG_ADC_CONTROL, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH}}  //ADC, A1
};
static const uint32_t pinCount = sizeof(pins) / sizeof(pins[0]);

TIM_HandleTypeDef TimHandle;
I2C_HandleTypeDef I2cHandle;
UART_HandleTypeDef UartHandle;
SPI_HandleTypeDef SpiHandle;
ADC_HandleTypeDef AdcHandle;

TIM_OC_InitTypeDef sConfig;
ADC_ChannelConfTypeDef adcChannel;

void board_init() 
{     
    HAL_Init();
    SystemClock_Config();
    enable_clocks();
    init_pins(pins, pinCount);
    tim_init();
    uart_init(); 
    i2c_init();
    spi_init();
    adc_init();
}

void board_deinit()
{
    __disable_irq();
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;
    for (uint32_t i = 0; i < 8; i++) {
        NVIC->ICER[i] = 0xFFFFFFFF;
        NVIC->ICPR[i] = 0xFFFFFFFF;
    }
    HAL_UART_DeInit(&UartHandle);
    HAL_RCC_DeInit();
}

void init_pins(pinConfiguration * pins, uint32_t pinCount) 
{
    for(uint32_t i = 0; i < pinCount; i++) 
    {
        GPIO_InitTypeDef pin = pins[i].pin;
        HAL_GPIO_Init(pins[i].port, &pin);
    }
}

void enable_clocks()
{
    __HAL_RCC_GPIOA_CLK_ENABLE(); 
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();
    __HAL_RCC_SPI1_CLK_ENABLE();
    __HAL_RCC_ADC_CLK_ENABLE();
}

void i2c_init()
{
    I2cHandle.Instance = I2C1;
    I2cHandle.Init.Timing = 0x00D00E28;
    I2cHandle.Init.AddressingMode =   I2C_ADDRESSINGMODE_7BIT;
    I2cHandle.Init.DualAddressMode  = I2C_DUALADDRESS_DISABLE;
    I2cHandle.Init.GeneralCallMode  = I2C_GENERALCALL_DISABLE;
    I2cHandle.Init.NoStretchMode    = I2C_NOSTRETCH_DISABLE; 
    I2cHandle.Init.OwnAddress1      = 0b10101010;

    HAL_I2C_Init(&I2cHandle);
}

void spi_init()
{
    SpiHandle.Instance               = SPI1;
    SpiHandle.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
    SpiHandle.Init.Direction         = SPI_DIRECTION_2LINES;
    SpiHandle.Init.CLKPhase          = SPI_PHASE_2EDGE;
    SpiHandle.Init.CLKPolarity       = SPI_POLARITY_HIGH;
    SpiHandle.Init.DataSize          = SPI_DATASIZE_8BIT;
    SpiHandle.Init.FirstBit          = SPI_FIRSTBIT_MSB;
    SpiHandle.Init.TIMode            = SPI_TIMODE_DISABLE;
    SpiHandle.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
    SpiHandle.Init.NSS               = SPI_NSS_SOFT;
    SpiHandle.Init.NSSPMode          = SPI_NSS_PULSE_DISABLE;
    SpiHandle.Init.Mode              = SPI_MODE_MASTER;
    HAL_SPI_Init(&SpiHandle);

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void uart_init()
{
    UartHandle.Instance        = USART2;
    UartHandle.Init.BaudRate     = BAUD_RATE;
    UartHandle.Init.WordLength   = UART_WORDLENGTH_8B;
    UartHandle.Init.StopBits     = UART_STOPBITS_1;
    UartHandle.Init.Parity       = UART_PARITY_NONE;
    UartHandle.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    UartHandle.Init.Mode         = UART_MODE_TX_RX;
    UartHandle.Init.OverSampling = UART_OVERSAMPLING_16;
    UartHandle.Init.HwFlowCtl    = UART_HWCONTROL_NONE;

    HAL_UART_Init(&UartHandle);
}

void adc_init()
{
    AdcHandle.Instance = ADC1;
    AdcHandle.Init.ClockPrescaler        = ADC_CLOCKPRESCALER_PCLK_DIV2;         
    AdcHandle.Init.Resolution            = ADC_RESOLUTION_12B;            
    AdcHandle.Init.DataAlign             = ADC_DATAALIGN_RIGHT;           
    AdcHandle.Init.ScanConvMode          = DISABLE;                     
    AdcHandle.Init.ContinuousConvMode    = ENABLE;                      
    AdcHandle.Init.NbrOfConversion       = 1;                            
    AdcHandle.Init.DiscontinuousConvMode = DISABLE;                      
    AdcHandle.Init.NbrOfDiscConversion   = 0;                             
    AdcHandle.Init.ExternalTrigConv      = ADC_SOFTWARE_START;           
    AdcHandle.Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_NONE;                 
    AdcHandle.Init.Overrun               = ADC_OVR_DATA_OVERWRITTEN;      

    HAL_ADC_Init(&AdcHandle);

    adcChannel.Channel = ADC_CHANNEL_6;
    adcChannel.Rank = 1;
    adcChannel.SamplingTime = ADC_SAMPLETIME_640CYCLES_5;
    adcChannel.Offset = 0;

    HAL_ADC_ConfigChannel(&AdcHandle, &adcChannel);
}

void tim_init()
{
    TimHandle.Instance = TIM2;

    TimHandle.Init.Prescaler         = PRESCALER;
    TimHandle.Init.Period            = PERIOD;
    TimHandle.Init.ClockDivision     = 0;
    TimHandle.Init.CounterMode       = TIM_COUNTERMODE_UP;
    TimHandle.Init.RepetitionCounter = 0;

    HAL_TIM_PWM_Init(&TimHandle);

    sConfig.OCMode       = TIM_OCMODE_PWM1;
    sConfig.OCPolarity   = TIM_OCPOLARITY_HIGH;
    sConfig.OCFastMode   = TIM_OCFAST_DISABLE;
    sConfig.OCNPolarity  = TIM_OCNPOLARITY_HIGH;
    sConfig.Pulse = PERIOD;
    HAL_TIM_PWM_ConfigChannel(&TimHandle, &sConfig, TIM_CHANNEL_2);
}

void SystemClock_Config(void)
{
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};

    /* MSI is enabled after System reset, activate PLL with MSI as source */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
    RCC_OscInitStruct.MSIState = RCC_MSI_ON;
    RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
    RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
    RCC_OscInitStruct.PLL.PLLM = 1;
    RCC_OscInitStruct.PLL.PLLN = 40;
    RCC_OscInitStruct.PLL.PLLR = 2;
    RCC_OscInitStruct.PLL.PLLP = 7;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        /* Initialization Error */
        while(1);
    }
    
    /* Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2 
        clocks dividers */
    RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;  
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;  
    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
    {
        /* Initialization Error */
        while(1);
    }
    
}

