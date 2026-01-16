#ifndef UTILITIES
#define UTILITIES

#include "main.h"

int _read(int fd, char* ptr, int len);
int _write(int file, char *ptr, int len);
uint32_t read_line(char * input, uint32_t len);
uint32_t split_string(char ** strings, char * string);

#endif

