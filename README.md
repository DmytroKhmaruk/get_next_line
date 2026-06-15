*This project has been created as part of the 42 curriculum by dkhmaruk.*

# get_next_line

## Description

`get_next_line` is a 42 project whose goal is to create a function that reads and returns one line at a time from a file descriptor.

The function prototype is:

```c
char *get_next_line(int fd);
```

Each call to `get_next_line()` returns:

- the next line from the file descriptor
- including the newline character (`\n`) if it exists
- `NULL` when there is nothing left to read or when an error occurs

The project helps practice:

- static variables
- file descriptors
- dynamic memory allocation
- linked lists
- buffer management
- memory leak prevention
- edge case handling

---

## Project Goal

The challenge is that the file may be larger than `BUFFER_SIZE`.

Instead of reading the whole file at once, the function reads chunks of data using `read()` and stores them until a full line is found.

My implementation uses a **linked list** to store each chunk read from the file descriptor.

This allows the program to:

- handle very large files
- work with very small `BUFFER_SIZE`
- avoid unnecessary string reallocations

---

# Algorithm Explanation

## 1. Reading data (`create_lst`)

The function continuously reads from the file descriptor until:

- a newline is found
- or EOF/error occurs

```c
read(fd, buf, BUFFER_SIZE);
```

Each buffer is stored as a new node in a linked list.

Example:

If file contains:

```text
Hello world
How are you
```

And `BUFFER_SIZE = 4`

The list may look like:

```text
["Hell"] -> ["o wo"] -> ["rld\n"] -> NULL
```

---

## 2. Detecting newline (`f_newline`)

This function checks the last node of the linked list and searches for `\n`.

If newline exists → stop reading.

If not → continue reading.

---

## 3. Creating final line (`g_line`)

The function calculates the exact length of the next line:

```c
len_b_n()
```

Then allocates memory for the final string and copies all characters from the linked list.

Example output:

```text
Hello world\n
```

---

## 4. Cleaning remaining data (`ft_clean`)

After returning one line:

- old nodes are freed
- remaining characters after `\n` are preserved

Example:

```text
Before cleanup:
["Hello\nWor"]

Returned:
"Hello\n"

Saved for next call:
["Wor"]
```

---

## 5. Bonus Part

The bonus version supports multiple file descriptors simultaneously.

Instead of:

```c
static t_list *lst;
```

I used:

```c
static t_list *lst[1024];
```

This allows independent reading from multiple files at the same time.

---

# Why I chose a linked list approach

I chose linked lists because:

- I don't know in advance how many reads will be needed
- `BUFFER_SIZE` may be very small
- appending new chunks is easier
- avoids repeatedly reallocating large strings

Alternative approach:

Many students use string joins (`ft_strjoin`) repeatedly, but that can be less efficient because it creates many temporary allocations.

---

# Instructions

## Compile mandatory part

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c
```

## Compile bonus part

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c
```

## Example usage

```c
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
	int fd;
	char *line;

	fd = open("test.txt", O_RDONLY);

	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
}
```

---

# Features

- Reads one line at a time
- Handles any `BUFFER_SIZE`
- Supports multiple file descriptors (bonus)
- Prevents memory leaks
- Works with large files
- Handles EOF correctly

---

# Resources

### Documentation

- `man read`
- `man malloc`
- `man free`
- `man open`
- 42 subject PDF

### Tutorials / references

- GeeksForGeeks — Linked Lists in C
- C documentation on file descriptors
- Stack Overflow discussions about static variables

---

# AI Usage

AI tools were used for:

- understanding edge cases
- debugging memory leaks
- discussing cleanup logic
- improving code readability

AI was **not used to generate the full project implementation**.

The final algorithm, implementation, debugging, and testing were completed manually.
