#include "main.h"

/**
 * print_unsigned_num - prints digits of an unsigned integer recursively
 * @num: unsigned integer to print
 *
 * Return: number of digits printed
 */
int print_unsigned_num(unsigned int num)
{
	int count = 0;

	if (num / 10)
		count += print_unsigned_num(num / 10);

	_putchar((num % 10) + '0');
	count++;

	return (count);
}

/**
 * print_int - prints a signed decimal integer (%d and %i)
 * @args: va_list containing the integer argument
 *
 * Return: total number of characters printed
 */
int print_int(va_list args)
{
	int n;
	unsigned int num;
	int count = 0;

	n = va_arg(args, int);
	if (n < 0)
	{
		_putchar('-');
		count++;
		num = -(unsigned int)n;
	}
	else
	{
		num = (unsigned int)n;
	}

	count += print_unsigned_num(num);
	return (count);
}
