# Beyond the Code: How AI Review Helped Me Improve My `_printf` Implementation

## 1. Introduction

The `_printf` project is part of the low-level programming journey. Its goal is to recreate some of the functionality of the standard C `printf` function.

My implementation supports the format specifiers `%c`, `%s`, `%%`, `%d`, and `%i`. It uses variadic functions to receive a variable number of arguments and `write()` to print characters to standard output.

I wrote the implementation myself and used Google to research concepts I needed to understand. After completing the initial version, I used Claude as a code reviewer to examine the code, identify possible issues, and explain why they mattered.

The purpose was not to ask AI to write or replace my code. I wanted to understand the implementation more deeply and evaluate the feedback critically.

## 2. Focus Area

My selected focus area was **Variadic Argument Handling (`va_list`)**.

This area is important because `_printf` accepts a variable number of arguments. In C, variadic functions use `va_list`, `va_start`, `va_arg`, and `va_end` to access those arguments.

The way `va_list` is passed between functions matters. Its implementation can vary between platforms, so passing it incorrectly may cause unexpected behavior.

I selected this area because I wanted to understand how argument traversal works and how to handle it safely when the format string is processed by helper functions.

## 3. AI Prompt

I provided Claude with my source and header files and used the following prompt:

> Act as an experienced C and systems programming code reviewer.
>
> Review my custom \_printf implementation carefully.
>
> Do not rewrite the code, provide patches, or fix the implementation. I want a review only.
>
> Evaluate the following areas:
>
> 1. Code structure and readability.
> 2. Correctness of the implementation.
> 3. Memory safety, especially variadic arguments, pointer usage, integer overflow, and buffer handling.
> 4. Edge cases and undefined behavior, including NULL values, malformed format strings, INT_MIN, and write failures.
> 5. Efficiency and possible performance issues.
>
> For every finding:
>
> - Identify the file and function.
> - Explain the issue and why it matters.
> - Assign a severity level (High, Medium, or Low).
> - State your confidence level.
> - Reference relevant C standards or technical documentation where possible.
>
> Do not assume that the code is incorrect without evidence.
> Clearly distinguish confirmed problems from potential issues.
> List any points you cannot verify from the supplied code.

## 4. Summary of AI Feedback

Claude returned nine findings:

1. **Variadic argument handling:** It raised a concern about passing `va_list` between functions and the possibility of incorrect argument traversal.
2. **Ignored write failures:** Some number-printing functions did not check whether `_putchar` successfully wrote a character.
3. **Unused helper functions:** It identified helper functions that were not used by the rest of the implementation.
4. **Output efficiency:** Printing one character per system call could affect performance.
5. **Header organization:** Some internal helper declarations were exposed in `main.h`.
6. **Integer counter overflow:** The output counter uses an `int`, which could overflow for extremely large output.
7. **EINTR handling:** The implementation did not retry a write operation interrupted by a signal.
8. **Trailing percent sign:** A format string ending with `%` needed explicit handling.
9. **Unsupported format specifiers:** The implementation needed a defined behavior for unsupported specifiers.

Claude also discussed edge cases such as `INT_MIN` and NULL strings.

The feedback gave me several areas to investigate. However, I treated the findings as points to verify rather than assuming every observation was automatically correct.

## 5. Critical Evaluation

The most important finding for my selected focus area was the handling of `va_list`.

Initially, the helper functions received `va_list` directly. After investigating how variadic arguments are traversed, I changed the implementation so that the helper functions receive a pointer to `va_list`.

The relevant function signatures became:

```c
static int handle_spec(char spec, va_list *args);
```

And:

```c
int print_int(va_list *args);
```

When retrieving an argument, the implementation now uses:

```c
va_arg(*args, int);
```

This allows the helper function to operate on the original argument list rather than relying on a separately passed `va_list` value.

I also updated the call in `_printf`:

```c
added = handle_spec(format[i + 1], &args);
```

This change was important because the representation of `va_list` is implementation-dependent. A function should not assume that passing it by value behaves identically across different platforms.

Another confirmed issue was the handling of `write()` failures in the number-printing functions. The original implementation did not consistently check the return value of `_putchar`.

I updated `print_unsigned_num` to check the result of each character write and propagate an error when a write fails. I also added a check when printing the negative sign in `print_int`.

I investigated the unused helper functions in `helpers.c` and confirmed that they were not used elsewhere in the project. I removed the unnecessary file.

### Testing and verification

After making the changes, I performed several checks.

**Compilation**

I compiled the source files using:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c -c
```

The compilation completed without errors.

**Betty style checks**

I ran the Betty checks on the C source and header files. The code passed the style checks.

**Variadic argument test**

I compared my `_printf` output with the standard `printf` using a string, an integer, and a character:

```c
_printf("Name: %s | Age: %d | Grade: %c\n",
        "Hessa", 25, 'A');
```

Both functions produced:

```text
Name: Hessa | Age: 25 | Grade: A
```

Their return values also matched:

```text
Return values: 33 33
```

**Integer boundary test**

I also tested `INT_MIN`, `INT_MAX`, zero, and negative values.

Both implementations produced the same output:

```text
[-2147483648][2147483647][0][-1][42]
[-2147483648][2147483647][0][-1][42]
Return values: 37 37
```

These tests gave me evidence that the updated implementation handled the tested arguments correctly, including the integer boundaries.

### Limitations of the AI feedback

Although Claude identified useful issues, its severity classifications were recommendations rather than definitive judgments. The importance of a finding depends on the project requirements, execution environment, and actual behavior.

Some findings also required additional investigation. For example, performance improvements and EINTR handling were not part of the changes I focused on implementing.

The tests I performed were useful, but they do not prove that the implementation is correct in every possible environment or for every possible input.

## 6. Reflection on AI as a Reviewer

Using Claude as a reviewer helped me look at my code from a different perspective. It identified areas that I had not considered carefully, especially the handling of `va_list` and the return values of `write()`.

The most valuable part was not simply receiving a list of findings. It was investigating each issue, understanding the technical reason behind it, and deciding whether a change was necessary.

I also learned that AI feedback should not replace independent testing or technical research. A finding can sound convincing but still needs to be checked against the actual code and the behavior of the C implementation.

This experience helped me improve both my code and my ability to review it. I became more aware of how low-level C behavior, function parameters, and system calls can affect program correctness.

## 7. Conclusion

This review helped me improve my `_printf` implementation, particularly its handling of variadic arguments and output errors.

I wrote the implementation myself, used technical research to understand the issues, and used Claude to support the review process. I then evaluated the findings and verified the changes through compilation, Betty checks, and comparison tests against the standard `printf`.

The main lesson I learned is that AI can be a useful code-review assistant, but understanding the feedback and verifying it independently are essential parts of the development process.



---

**GitHub Repository:** https://github.com/hessa-tu3/holbertonschool-printf

**Published Article:** https://medium.com/@hessa.alturiqi/beyond-the-code-how-ai-review-helped-me-improve-my-printf-implementation-aca897f92546
