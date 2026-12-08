# holbertonschool-printf

A custom implementation of the C printf function.

## Prototype

`int _printf(const char *format, ...);`

## Supported specifiers

| Specifier | Output |
|-----------|--------|
| %c | a character |
| %s | a string |
| %% | a percent sign |

## Compilation

`gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c`

## Example

`_printf("Name: %s\n", "Hessa");`
