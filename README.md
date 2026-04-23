*This project has been created as part of the 42 curriculum by anasimi.*

---

# get_next_line

## Description

**get_next_line** is a C project whose goal is to implement a function that reads a file **line by line** from a file descriptor.

The function must return **one line at a time**, including the terminating newline character `\n` (except at end of file if no newline exists).
It must work correctly for **any buffer size**, handle **multiple calls**, and manage memory properly.

This project focuses on:

* understanding low-level file reading with `read()`
* managing memory dynamically
* handling persistent data between function calls using `static` variables

---

## Instructions

### Files

The project is composed of the following files:

* `get_next_line.c`
* `get_next_line_utils.c`
* `get_next_line.h`

### Compilation

The project must be compiled with a configurable buffer size using `-D BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

You can change the buffer size to test edge cases:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=9999
```

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd = open("file.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

---

## Algorithm Explanation and Justification

The core idea of the algorithm is to **read as little as possible** and return **exactly one line per function call**.

### 1. Reading in small chunks

* The function uses `read()` with a buffer of size `BUFFER_SIZE`.
* `read()` does not understand lines, it only reads raw bytes.
* Therefore, we repeatedly read until a newline `\n` is found or until EOF.

### 2. The static stash

```c
static char *stash;
```

* A static variable is used to **store leftover data** between calls.
* After returning a line, the remaining characters (after `\n`) are kept in `stash`.
* On the next call, reading continues using both:

  * the leftover data in `stash`
  * new data from `read()`

This avoids rereading data and respects the constraint of not using global variables.

### 3. Extracting a line

* Once a newline is detected in the stash:

  * the line is extracted from the beginning up to `\n`
  * the remaining part is duplicated and stored back in `stash`
* If no newline exists and EOF is reached:

  * the remaining content is returned as the last line

### 4. Why this algorithm is correct

* It works with **BUFFER_SIZE = 1**, which is the hardest case.
* It avoids reading the entire file at once.
* It ensures correct memory management (no leaks, no double frees).
* It strictly follows the project constraints.

---

## Technical Choices

* `static` variable is used only for the stash to preserve data between calls.
* Helper functions are separated for clarity:

  * reading and concatenation
  * line extraction
* Pointer arithmetic is used to efficiently locate `\n`.

---

## Resources

### Documentation and References

* `man 2 read`
* `man 2 open`
* GNU C Library documentation
* 42 subject PDF: *get_next_line*

### Use of AI

AI was used as a **learning and explanation tool**:

* to clarify concepts such as `static` variables, file descriptors, and pointer arithmetic
* to review algorithm logic and edge cases
* to help write clear documentation (README)

All implementation decisions and code logic were fully understood and written by the author.

---

## Summary

**get_next_line** is a foundational project that teaches:

* low-level I/O
* memory management
* state persistence across function calls
* robust algorithm design under strict constraints

It is a key step in mastering C programming at 42.
