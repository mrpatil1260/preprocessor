# C Preprocessor (Mini Project)

A learning-oriented C program that demonstrates selected preprocessing tasks: removing comments, handling basic `#include` directives, and expanding object-like and function-like macros.

## Features

- Removes single-line and multi-line comments while preserving comment-like text inside string and character literals.
- Handles basic system and local header includes.
- Supports simple object-like macros (for example, `#define LIMIT 10`).
- Supports basic function-like macros (for example, `#define SQUARE(x) ((x) * (x))`).
- Writes the processed output to a `.i` file.

## Project files

| File | Purpose |
| --- | --- |
| `main.c` | Validates command-line input and creates the output file |
| `preprocessor.h` | Shared definitions and function declarations |
| `comment.c` | Comment removal |
| `files.c` | Basic include-file handling |
| `macros.c` | Macro storage and expansion |
| `process_file.c` | Coordinates preprocessing |
| `test_file.c` | Sample input used to demonstrate the features |
| `Makefile` | Build and clean targets |

## Build

Requirements: GCC and GNU Make.

```bash
make
```

## Run

```bash
./mypreprocessor test_file.c
```

The program writes the result to `test_file.i`.

To remove generated object files and the executable:

```bash
make clean
```

## Scope and limitations

This is an educational mini preprocessor, not a complete implementation of the C standard preprocessor. It supports a limited subset of preprocessing behavior. Complex include search paths, conditional directives such as `#if` / `#ifdef`, variadic macros, token pasting, stringification, recursive macro expansion, and full compiler-compatible preprocessing are outside its current scope.

Review and test the implementation against your institute's requirements before relying on it for other C programs.

## Source attribution

The source files in this repository are based on the institute-assigned project originally published by **Aayush Bhargava**:

- Original repository: https://github.com/aayush-bhargava/preprocessor-system

This repository is a personal copy for learning and institute project work. Original authorship is credited; the code is not being represented as wholly original work.
