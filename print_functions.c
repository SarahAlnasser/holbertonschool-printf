#include <unistd.h>
#include "main.h"

/**
 * _putchar - writes one character to the standard output
 * @c: the character to print
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_string - prints a string
 * @s: the string to print
 *
 * Return: the number of characters printed
 */
int print_string(char *s)
{
	int count = 0;

	if (s == NULL)
		s = "(null)";
	while (s[count] != '\0')
	{
		_putchar(s[count]);
		count++;
	}
	return (count);
}

/**
 * print_number - prints an integer
 * @n: the integer to print
 *
 * Return: the number of characters printed
 */
int print_number(int n)
{
	unsigned int num = n;
	unsigned int divisor = 1;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -num;
	}
	while (num / divisor > 9)
		divisor *= 10;
	while (divisor > 0)
	{
		count += _putchar('0' + (num / divisor) % 10);
		divisor /= 10;
	}
	return (count);
}

/**
 * print_base - prints an unsigned integer in a given base
 * @n: the number to print
 * @base: the base, from 2 to 16
 * @digits: the characters used as digits
 *
 * Return: the number of characters printed
 */
int print_base(unsigned int n, unsigned int base, char *digits)
{
	int count = 0;

	if (n >= base)
		count += print_base(n / base, base, digits);
	count += _putchar(digits[n % base]);
	return (count);
}
