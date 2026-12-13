#include "main.h"

/**
 * print_str - prints a string of characters
 * @str: string to print
 *
 * Return: number of characters printed
 */
static int print_str(char *str)
{
	int count = 0;

	if (str == NULL)
		str = "(null)";

	while (str[count] != '\0')
	{
		_putchar(str[count]);
		count++;
	}

	return (count);
}

/**
 * handle_spec - handles conversion specifiers after '%'
 * @spec: specifier character
 * @args: variadic argument list
 *
 * Return: number of characters printed, or -1 on invalid trailing '%'
 */
static int handle_spec(char spec, va_list args)
{
	if (spec == 'c')
	{
		_putchar((char)va_arg(args, int));
		return (1);
	}
	if (spec == 's')
		return (print_str(va_arg(args, char *)));
	if (spec == '%')
	{
		_putchar('%');
		return (1);
	}
	if (spec == 'd' || spec == 'i')
		return (print_int(args));

	_putchar('%');
	_putchar(spec);
	return (2);
}

/**
 * _printf - produces output according to a format string
 * @format: character string containing directives
 *
 * Return: number of characters printed, or -1 on failure
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0;
	int count = 0;
	int added;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			added = handle_spec(format[i + 1], args);
			if (added < 0)
			{
				va_end(args);
				return (-1);
			}
			count += added;
			i += 2;
		}
		else
		{
			_putchar(format[i]);
			count++;
			i++;
		}
	}
	va_end(args);
	return (count);
}
