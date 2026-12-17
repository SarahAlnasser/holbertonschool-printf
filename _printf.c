#include <stdlib.h>
#include "main.h"

/**
 * print_unsigned - prints an unsigned integer in the base of a specifier
 * @c: the specifier (b, u, o, x or X)
 * @n: the number to print
 *
 * Return: the number of characters printed
 */
int print_unsigned(char c, unsigned int n)
{
	if (c == 'b')
		return (print_base(n, 2, "01"));
	if (c == 'o')
		return (print_base(n, 8, "01234567"));
	if (c == 'x')
		return (print_base(n, 16, "0123456789abcdef"));
	if (c == 'X')
		return (print_base(n, 16, "0123456789ABCDEF"));
	return (print_base(n, 10, "0123456789"));
}

/**
 * print_specifier - prints the argument that matches a specifier
 * @c: the character after the %
 * @args: the list of arguments
 *
 * Return: the number of characters printed
 */
int print_specifier(char c, va_list *args)
{
	if (c == 'c')
		return (_putchar(va_arg(*args, int)));
	if (c == 's')
		return (print_string(va_arg(*args, char *)));
	if (c == 'd' || c == 'i')
		return (print_number(va_arg(*args, int)));
	if (c == 'b' || c == 'u' || c == 'o' || c == 'x' || c == 'X')
		return (print_unsigned(c, va_arg(*args, unsigned int)));
	if (c == '%')
		return (_putchar('%'));
	return (_putchar('%') + _putchar(c));
}

/**
 * _printf - prints output according to a format
 * @format: the string that contains the text and the specifiers
 *
 * Return: the number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			count += _putchar(format[i]);
			continue;
		}
		i++;
		if (format[i] == '\0')
		{
			va_end(args);
			return (-1);
		}
		count += print_specifier(format[i], &args);
	}
	va_end(args);
	return (count);
}
