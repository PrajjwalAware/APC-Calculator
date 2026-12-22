# Arbitrary Precision Calculator (APC)

A command-line calculator written in **C** that performs arithmetic on large signed integers using a **doubly linked list (DLL)**. Each decimal digit is stored in a separate node, so the calculations are not limited by the range of C's built-in integer types.

## Features

- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`x` or `X`)
- Integer division (`/`)
- Positive and negative operands
- Input validation for numbers and operators
- Division-by-zero validation
- Leading-zero removal and correct handling of negative zero
- Dynamic memory management for operand and result lists

## Project structure

| File | Purpose |
| --- | --- |
| `main.c` | Command-line entry point, operand signs, operation selection and result display |
| `apc.h` | Shared declarations, constants and DLL node structure |
| `apc.c` | DLL operations, input validation and utility functions |
| `add.c` | Addition using carry |
| `sub.c` | Subtraction using borrow |
| `mul.c` | Multiplication using partial products |
| `div.c` | Integer division using repeated subtraction |
| `Makefile` | Build and clean commands |

## Requirements

- GCC (or another C compiler compatible with the source)
- GNU Make (optional; you can compile directly with GCC)

## Build

### Using GCC

Run this command from the project directory:

```bash
gcc -Wall -Wextra -std=c11 main.c apc.c add.c sub.c mul.c div.c -o apc
```

On Windows, you can use `-o apc.exe` instead.

### Using Make

```bash
make
```

To remove generated build files:

```bash
make clean
```

## Usage

```bash
./apc <number1> <operator> <number2>
```

Windows:

```powershell
.\apc.exe <number1> <operator> <number2>
```

Examples:

```bash
./apc 12344 + 56789
./apc 100000000000000000000 - 99999999999999999999
./apc -12345 x 6789
./apc 987654321 / 12345
```

Supported operators: `+`, `-`, `x`, `X`, `/`.

For negative operands, keep the minus sign attached to the number (for example, `-12345`).

## Implementation overview

The calculator stores each operand as a doubly linked list of decimal digits. The most significant digit is at the head and the least significant digit is at the tail.

- Addition and subtraction process digits from the tail toward the head.
- Multiplication builds partial products and adds them.
- Division processes the dividend from left to right and uses repeated subtraction to determine each quotient digit.
- The sign of the result is handled separately from the digit lists.

## Current scope and limitations

- Division returns an **integer quotient**; fractional/decimal results are not implemented.
- Division uses repeated subtraction, which is straightforward but can be slow for very large operands.
- The implementation is intended for integer arithmetic; floating-point input is not supported.
- No automated test suite is included in the repository yet.

## Author

**Prajjwal M. Aware**
