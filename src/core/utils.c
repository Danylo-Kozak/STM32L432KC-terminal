#include "utils.h"

extern UART_HandleTypeDef UartHandle;

int _write(int file, char *ptr, int len)
{
  HAL_UART_Transmit(&UartHandle, (uint8_t *)ptr, len, HAL_MAX_DELAY);
  return len;
}

int _read(int fd, char* ptr, int len) 
{
  HAL_UART_Receive(&UartHandle, (uint8_t *)ptr, 1, HAL_MAX_DELAY);
  return 1;
}

uint32_t read_line(char * input, uint32_t len)
{
    char ch;
    uint32_t i = 0;
    ch = getchar();
    while (ch != '\n' && i < len)
    {
      input[i] = ch;
      ch = getchar();
      i++;
    } 
    input[i] = '\0';
    return i;
}

uint32_t split_string(char ** strings, char * string)
{
  uint32_t i = 0;
  char * temp_string = strtok(string, " ");
  while(temp_string != NULL) 
  {
    strings[i] = temp_string;
    temp_string = strtok(NULL, " ");
    i++;
  }
  return i;
}