#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _printf(const char *format, ...);
int _putchar(char c);
int print_string(char *s);
int print_number(int n);
int print_base(unsigned int n, unsigned int base, char *digits);
int print_unsigned(char c, unsigned int n);
int print_specifier(char c, va_list *args);

#endif /* MAIN_H */
