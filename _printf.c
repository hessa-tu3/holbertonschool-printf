#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: the format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	int i = 0, count = 0;
	va_list args;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1] == '\0')
		{
			va_end(args);
			return (-1);
		}
		if (format[i] == '%' && format[i + 1] == 'c')
		{
			count += print_char(va_arg(args, int));
			i += 2;
		}
		else if (format[i] == '%' && format[i + 1] == 's')
		{
			count += print_string(va_arg(args, char *));
			i += 2;
		}
		else if (format[i] == '%' && format[i + 1] == '%')
		{
			count += print_char('%');
			i += 2;
		}
		else
		{
			count += print_char(format[i]);
			i++;
		}
	}
	va_end(args);
	return (count);
}
