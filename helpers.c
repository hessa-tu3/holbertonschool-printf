#include "main.h"

/**
 * print_char - prints one character
 * @c: the character to print
 *
 * Return: 1
 */
int print_char(char c)
{
	write(1, &c, 1);
	return (1);
}

/**
 * print_string - prints a string
 * @s: the string to print
 *
 * Return: number of characters printed
 */
int print_string(char *s)
{
	int j = 0;

	if (s == NULL)
		s = "(null)";
	while (s[j] != '\0')
	{
		print_char(s[j]);
		j++;
	}
	return (j);
}
