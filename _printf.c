#include "main.h"

/**
 * _putchar - writes a character c to stdout
 * @c: character to print
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * handle_spec - handles conversion specifiers after '%'
 * @spec: specifier character
 * @args: variadic argument list
 *
 * Return: number of characters printed, or -1 on error
 */
static int handle_spec(char spec, va_list args)
{
	char *str;
	int count = 0;

	if (spec == 'c')
		return (_putchar((char)va_arg(args, int)));
	if (spec == 's')
	{
		str = va_arg(args, char *);
		if (str == NULL)
			str = "(null)";
		while (str[count] != '\0')
		{
			if (_putchar(str[count]) == -1)
				return (-1);
			count++;
		}
		return (count);
	}
	if (spec == '%')
		return (_putchar('%'));
	if (spec == 'd' || spec == 'i')
		return (print_int(args));

	if (_putchar('%') == -1)
		return (-1);
	if (_putchar(spec) == -1)
		return (-1);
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
			if (_putchar(format[i]) == -1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			i++;
		}
	}
	va_end(args);
	return (count);
}
