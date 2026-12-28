*This project has been created as part of the 42 curriculum by gunovell.*

# get_next_line

## Description

`get_next_line` is a C function that reads from a file descriptor and returns one line per call:

```c
char	*get_next_line(int fd);
```

- The returned line includes its terminating `\n`, except for a last line that has none.
- It returns `NULL` when there is nothing left to read or when an error occurs.
- The returned string is allocated with `malloc`: the caller must `free` it.

The goal of the project is to practice file descriptors, `read`, dynamic memory management and static variables.

## Instructions

### Files

| File | Content |
|---|---|
| `get_next_line.c` | Main function and line extraction |
| `get_next_line_utils.c` | String and memory helpers |
| `get_next_line.h` | Prototypes and default `BUFFER_SIZE` |
| `test_folder/` | Large text file used for testing |

### Usage example

Create a `main.c` at the root of the repository:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test_folder/bible.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

### Compilation and execution

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
./gnl
```

`BUFFER_SIZE` is the number of bytes requested from each `read` call. It can be changed at compile time; a default value is defined in `get_next_line.h`. If it is zero or negative, `get_next_line` returns `NULL`.

To check that the output matches the input file:

```bash
./gnl > output.txt
cmp test_folder/bible.txt output.txt && echo OK
```

## Algorithm

`read` returns blocks of bytes that do not match line boundaries: one block may stop in the middle of a line, or contain the end of one line and the start of the next. The extra bytes must be kept between two calls, which is the role of a `static char *stash`.

Each call allocates a read buffer of `BUFFER_SIZE + 1` bytes on the heap, frees it before returning, and works in three steps:

1. **Fill the stash.** While the stash contains no `\n` and the end of the file is not reached, read `BUFFER_SIZE` bytes and append them to the stash (`ft_strjoin`).
2. **Extract the line.** Copy the stash up to and including the first `\n`, or the whole stash if there is none (`process_line`).
3. **Keep the remainder.** Copy what follows the line into a new string and free the old stash (`liberate_stash`).

### Why this approach

- Reading stops as soon as a full line is available, so the file is never loaded entirely in advance.
- A single dynamic string is simple to reason about and works with any line length, limited only by available memory.
- The trade-off is that the stash is copied and scanned again after each read. With a very small `BUFFER_SIZE` and very long lines, the repeated appends make the cost grow quadratically. With a very large `BUFFER_SIZE` and a large file, the stash holds a lot of data that is copied again for every line. A linked list of blocks would avoid these copies, at the price of more complex code.

### Limitations

- A single stash is shared by all calls, so alternating between several file descriptors mixes their content.
- The read buffer is allocated on the heap, so a large `BUFFER_SIZE` does not overflow the stack, but it uses more memory and can make line extraction much slower.

### Memory management

On errors and at the end of the file, `make_it_free` frees both the stash and the buffer and sets the pointers to `NULL`. It takes pointers to pointers so that the static `stash` is really reset, and returns `NULL` so that it can be used directly in a `return` statement.

## Resources

### References

- `man 2 read`, `man 2 open`, `man 3 malloc`, `man 3 free`
- Brian W. Kernighan and Dennis M. Ritchie, *The C Programming Language*, 2nd edition
- [cppreference: static storage duration](https://en.cppreference.com/w/c/language/storage_duration)

### Use of AI

Claude (Anthropic) was used for the following tasks:

- **Code review** of the first versions of `get_next_line.c` (loop condition, types, memory allocation).
- **Debugging** segmentation faults, including the handling of a `NULL` stash.
- **Testing**: generating test text files.
- **Documentation**: helped writing this README.
