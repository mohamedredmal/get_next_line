*This project has been created as part of the 42 curriculum by mohfanid.*

# Get Next Line

## Description

Get Next Line is a project from the 42 curriculum, written in C.

The objective of this project is to develop a function that reads a file descriptor one line at a time.

The function `get_next_line()` returns one line every time it is called. It allows a program to read a file progressively, without loading the entire file into memory.

The returned line includes the newline character (`\n`) if one is present. When there is nothing left to read, or an error occurs, the function returns `NULL`.

This project introduces important C programming concepts, including file descriptors, static variables, dynamic memory allocation, pointers, and memory management.

## Algorithm and Technical Choices

### 1. General Approach

The implementation uses a buffer and a persistent storage string called `stash`.

Instead of reading the entire file at once, the program reads a limited number of bytes determined by `BUFFER_SIZE`.

The algorithm follows these steps:

1. Read data from the file descriptor using `read()`.
2. Append the newly read data to `stash`.
3. Search for a newline character (`\n`) in `stash`.
4. Continue reading until a newline is found or the end of the file is reached.
5. Extract the first line from `stash`.
6. Preserve the remaining characters for the next function call.
7. Return the extracted line.

### 2. Why Use a Static Variable?

A static variable named `stash` is used inside `get_next_line()`.

Unlike a normal local variable, a static local variable preserves its value between function calls.

This is essential because a single call may read more data than is needed for the current line.

For example, with the following file:

```text
Hello
World
42 School
```

The first call might read several lines or parts of several lines into memory. After returning `Hello\n`, the remaining content must be preserved.

The static `stash` allows the next call to continue from the remaining data without losing previously read characters.

### 3. Buffer and Stash

Two different memory areas are used:

- **Buffer:** A temporary memory area that receives data from `read()`. Its size is determined by `BUFFER_SIZE`.
- **Stash:** A dynamically allocated string that stores accumulated data and preserves characters that have not yet been returned.

The buffer is reused during reading, while the stash keeps the data needed across function calls.

### 4. Reading and Extracting Lines

The implementation separates the algorithm into helper functions:

- `read_from_file()`: Reads data from the file descriptor and appends it to the stash until a newline is found or EOF is reached.
- `get_line()`: Extracts the first line from the stash and allocates memory for it.
- `get_rst()`: Extracts the remaining content after the returned line and updates the stash.
- `extract_line()`: Coordinates the extraction of the line and the update of the remaining stash.

This separation makes the code easier to understand, maintain, and debug.

### 5. Memory Management

Dynamic memory allocation is necessary because the length of a line is not known in advance.

The project uses `malloc()` to allocate memory for the buffer, extracted lines, and updated stash.

The function `free()` is used to release memory that is no longer needed.

Each allocation has to be managed carefully to avoid memory leaks, invalid memory access, and dangling pointers.

### 6. Why This Algorithm?

Reading the file in chunks is more efficient than loading the entire file into memory.

The use of a persistent stash makes it possible to handle lines longer than `BUFFER_SIZE`, preserve extra characters, and return one line per call.

Separating reading, extraction, and remainder management into helper functions also makes the implementation easier to reason about.

## Instructions

### Compilation

The project can be compiled using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

`BUFFER_SIZE` determines the maximum number of bytes requested by each call to `read()`.

You can change it during compilation:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=5
-D BUFFER_SIZE=42
-D BUFFER_SIZE=10000
```

If `BUFFER_SIZE` is not defined during compilation, the default value specified in `get_next_line.h` is used.

### Execution

Run the compiled program:

```bash
./gnl
```

A test `main.c` can be used to open a file, repeatedly call `get_next_line()`, display each returned line, and free the allocated memory.

The test `main.c` is only for local testing and should not be included in the submitted project unless required.

### Suggested Tests

The implementation should be tested with:

- Empty files.
- Files containing one or multiple lines.
- Files ending with a newline.
- Files without a final newline.
- Empty lines.
- Lines longer than `BUFFER_SIZE`.
- Different `BUFFER_SIZE` values.
- Invalid file descriptors.
- End-of-file conditions.
- Repeated calls to `get_next_line()`.

Memory leaks can be checked using Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

## Resources

The following resources were used to understand the concepts and requirements of this project.

### Documentation and Articles

- [Codequoi – Local, Global and Static Variables in C](https://www.codequoi.com/en/local-global-static-variables-in-c/)  
  Used to understand the scope, lifetime, and behavior of static variables.

- [GeeksforGeeks](https://www.geeksforgeeks.org/)  
  Used as an additional reference for C programming concepts, pointers, memory allocation, and file handling.

- [Linux man-pages – read()](https://man7.org/linux/man-pages/man2/read.2.html)  
  Used to understand the `read()` system call and its return values.

- [Linux man-pages – open()](https://man7.org/linux/man-pages/man2/open.2.html)  
  Used to understand file descriptors and opening files.

### AI Usage

ChatGPT was used as a learning and clarification tool throughout this project.

It helped me understand and review concepts such as:

- Static variables and their lifetime.
- File descriptors and system calls.
- The relationship between the program, kernel, processor, and file system.
- Buffer management and the purpose of `BUFFER_SIZE`.
- Pointers and double pointers.
- Dynamic memory allocation and `free()`.
- Memory ownership and the handling of the stash.
- Understanding the algorithm and debugging possible errors.

AI assistance was mainly used for explanations, conceptual guidance, and reviewing implementation decisions. The goal was to understand the concepts and develop the implementation independently.

## What I Learned

Through this project, I improved my understanding of:

- File handling in C.
- Reading data using file descriptors.
- Static variables and their lifetime.
- Pointers and double pointers.
- Dynamic memory allocation and memory management.
- Handling EOF and reading errors.
- Designing an algorithm using smaller helper functions.
