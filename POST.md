# What an AI reviewer got right and wrong about a small printf

## 1. Introduction

This `_printf` gives the right output and the right return value as long as writing succeeds. When writing fails, `_printf("%s", "hello")` prints nothing and still returns 5. This post looks at whether an AI reviewer could find that, and how much of its review holds up.

The project is a small version of the C library’s `printf`, part of the Holberton School curriculum. This post analyzes the version in my own GitHub repository, which is separate from our team’s original. The code was left unchanged.

The code has three layers:

- **Parsing:** `_printf` walks the format string, prints ordinary characters and detects `%`.
- **Dispatch:** `print_specifier` reads the matching argument and picks a printer. `print_unsigned` chooses the number base.
- **Output:** `print_string`, `print_number` and `print_base` all send characters through `_putchar`, which calls `write`.

It supports `%c`, `%s`, `%d`, `%i`, `%b`, `%u`, `%o`, `%x`, `%X` and `%%`. It has no flags, width, precision or length modifiers. The review covers every file, with the deepest attention on one area.

## 2. Focus area: error handling and edge cases

I chose error handling because `printf` reports everything through one `int`. That number has to mean “how many characters were printed” and also “something went wrong”. If the two meanings mix, the caller cannot trust either one.

The area covers four questions:

- What happens with a NULL format or a NULL string?
- What happens with an unknown specifier or a lone `%` at the end?
- Do boundary values such as `INT_MIN` and zero work?
- Is the return value still correct when output fails?

## 3. The AI prompt

The reviewer was Claude Sonnet. It received this prompt, followed by the full source of `main.h`, `_printf.c` and `print_functions.c`. It was told to answer from reading alone, without running anything.

```text
Act as a senior C code reviewer. Below is the complete source code of a simplified printf implementation written in C (gnu89), split into _printf.c, print_functions.c and main.h. It supports the specifiers %c, %s, %d, %i, %b, %u, %o, %x, %X and %%.

Review the entire codebase and give me feedback on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

Pay special attention to error handling and edge cases: NULL handling, invalid specifiers, boundary conditions, undefined behavior, and whether the return value is always correct.

For each point, name the file and function, explain the reasoning, and say how confident you are. Do not rewrite the code, do not optimize it, and do not give me fixed versions. I only want a review.
```

## 4. Summary of the AI feedback

The AI found no wrong results when output succeeds, and put most of its concern on what happens when it fails.

- **Structure:** small, documented helpers, but too many are exposed in `main.h`. It also said `<stdlib.h>` is included and never used.
- **Correctness:** NULL strings, `INT_MIN`, zero and `%%` are handled properly. It ranked the unknown-specifier line first, because C does not fix which of its two `_putchar` calls runs first.
- **Memory safety:** no reads past the end of the format, and the `va_list` is shared correctly. `print_base` would crash with a base of 0 or 1, though `_printf` never passes one.
- **Error handling:** a failed `write` adds -1 to the count, while `print_string` ignores failures completely.
- **Efficiency:** every character costs one `write` system call.

## 5. Critical evaluation

The AI found the most serious weakness, but ranked it second, partly misread its cause, and stated one false fact with high confidence. Its main claims were tested on Linux.

### The return value cannot be trusted when output fails

Both functions were run with output sent to `/dev/full`, a Linux device that rejects every write. Nothing was printed in any of these cases, and the real `printf` returned -1 every time. `_printf` returned:

- `"hello"` → **-5**
- `"%d", -42` → **-3**
- `"%s", "hello"` → **5**
- `"abc%s", "xyz"` → **0**

Two habits in the code cause this. `_putchar` returns -1 on failure, and most callers add that to the count as if it were a length. `print_string` does the reverse: it ignores the result and counts the character anyway.

The third case is the dangerous one. A caller that checks for a negative value would believe the text was printed. In the last case the two habits cancel out and give 0, which looks like an empty string. The comment above `_printf` promises -1 on error, so the code breaks its own documentation.

### Where I disagree with the AI

**It said `<stdlib.h>` is unused. That is false.** `_printf.c` compares `format` with `NULL`, and `<stdlib.h>` is the only header there that defines it. Removing the line from a scratch copy stopped the build with `'NULL' undeclared`. The AI rated this claim high confidence.

**It ranked evaluation order above write failures.** The point is valid: in `_putchar('%') + _putchar(c)`, C does not say which call runs first. But GCC and Clang printed the correct order at all five optimization levels tested. The return value problem produces wrong results today, so it should come first.

**It blamed the error problem partly on writing one character at a time.** I think that is the wrong cause. The count is wrong because failures are added to it or ignored. Code that writes one character at a time and stops at the first failure could still return -1 correctly.

### Every claim, classified

**Correct and useful**

- Failed writes corrupt the return value: returned -5, -3, 5 and 0 where `printf` returned -1.
- `print_string` ignores failures: returned 5 with nothing printed.
- `%ld` shifts later arguments: `_printf("%ld %d", 5L, 7)` prints `%ld 5`.
- NULL string, `INT_MIN` and zero are safe: output and return value match `printf`.
- One system call per character: a 1,000-character string made 1,000 `write` calls.
- Output can appear out of order with stdio: with output piped, `_printf` text came before earlier `printf` text.

**Correct, but low impact or overrated**

- `print_base` is unsafe with base 0: it crashed when called directly, but is not reachable from `_printf`.
- Evaluation order of the unknown-specifier line: never swapped with GCC or Clang.

**Superficial or generic**

- Rename or move helpers, use a table: style preferences that change no behavior.

**Incorrect or misleading**

- `<stdlib.h>` is unused: incorrect, because the build fails without it.
- Per-character writing causes the error problem: misleading, because the cause is how failures are counted.

### What the AI missed

The compiler cannot check arguments passed to `_printf`. GCC with `-Wall` warns about `printf("%d\n")` with the argument missing. The same mistake with `_printf` compiles silently, even with `-Wall -Wextra -Werror -pedantic`.

### What I could not verify

The AI warned that a signal could interrupt `write` and drop a character, and that output beyond `INT_MAX` characters would overflow the counter. Both are plausible from reading the code, but neither was tested.

## 6. Reflection on AI as a reviewer

**Strengths.** The AI followed an error value through several functions and predicted the exact result of -5 for a five-character string. Ordinary tests miss this, because output almost never fails while testing.

**Limitations.** Its ranking did not match real impact. It also mixed style advice with real bugs, leaving the reader to sort them.

**Risks in low-level C.** The false claim about `<stdlib.h>` looked exactly like the true ones, with the same “high” confidence. Anyone who followed it would have broken the build. That mistake is easy to catch because the compiler complains. A similar mistake about memory or undefined behavior might show no symptom at all.

There is also a limit in this setup. The prompt asked directly about return values, so this does not prove the AI would find the bug without that hint.

## 7. Conclusion

AI is useful for reviewing systems code when its claims are treated as things to test. It is strong at tracing paths people rarely test, such as output failures. It should not be trusted on its confidence level alone.

My rule after this project is simple: no claim is accepted until a test, the compiler or the documentation supports it. Here, that rule confirmed a real bug in the code and caught a false statement from the AI reviewing it.
