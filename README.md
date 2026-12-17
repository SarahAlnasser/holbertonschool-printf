# _printf

My own version of the C library function printf.

Supported specifiers:

- %c : character
- %s : string
- %d, %i : signed integer
- %b : unsigned integer in binary
- %u : unsigned integer in decimal
- %o : unsigned integer in octal
- %x, %X : unsigned integer in hexadecimal
- %% : percent sign

Compile with:

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c
