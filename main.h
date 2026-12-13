#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>

int _putchar(char c);
int _printf(const char *format, ...);
int print_unsigned_num(unsigned int num);
int print_int(va_list args);

#endif /* MAIN_H */
