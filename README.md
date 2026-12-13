*This project has been created as part of the 42 curriculum by msoulmi.*

# get_next_line

## Description

`get_next_line` is a C function that reads from a file descriptor and returns
one line per call. The returned line includes its terminating newline character `\n` when one
is present. If the final line ends at EOF (End of file) without a newline, that line is
returned without adding one. The function returns `NULL` when there is no more
input to return or when a read or allocation error occurs.

The mandatory implementation consists of:

- `get_next_line.c` — the public function and its reading and buffering logic.
- `get_next_line_utils.c` — helper functions used by the implementation.
- `get_next_line.h` — the function and helper declarations, plus the default
  `BUFFER_SIZE`.

This implementation uses one static linked list and supports reading one file
descriptor at a time.

## Instructions

There is no Makefile in this project. Compile the source files together with
your own program that calls `get_next_line`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=n \
  main.c get_next_line.c get_next_line_utils.c -o example
```

`BUFFER_SIZE` controls how many bytes are requested in each `read` call. The
header defines a default value of `10`, so the `-D BUFFER_SIZE=n` option can be
omitted if desired. The subject requires the implementation to work with
different positive buffer sizes.

Include `get_next_line.h` in the program that calls the function. For example:

```c
#include "get_next_line.h"
#include <stdlib.h>
#include <stdio.h>

int	main(void)
{
	char	*line;

	line = get_next_line(0);
	if (line)
	{
		printf("%s", line);
		free(line);
	}
	return (0);
}
```

Each non-`NULL` line returned by `get_next_line` is dynamically allocated and
must be freed by the caller.

## Algorithm and design choices

The function keeps its state in one static pointer to a linked list
(`static t_list *list`). Each node holds one chunk of data returned by `read`.

Each call works in three steps:

1. **Read (`create`)**: if the leftover node from the previous call already
   contains a `\n`, nothing is read. Otherwise, `read` is called in chunks of
   `BUFFER_SIZE` bytes. Each chunk is stored in a new node at the end of the
   list, and reading stops as soon as the newest chunk contains a `\n` or
   `read` returns 0 (end of file).
2. **Build the line (`get_line`)**: `line_len` counts the characters from the
   first node up to and including the first `\n` (or to the end of the list).
   The line is allocated once with that size, and `copy_line` copies the
   characters into it.
3. **Clean up (`free_list`)**: the text after the `\n` in the last node is
   copied into a new buffer (`get_rest`). All old nodes are freed, and the
   leftover, if any, becomes the only node of the new list. If nothing is
   left, the list becomes `NULL`.

**Why a linked list?** Each chunk is copied only once, when the final line is
built. A single growing string would need a new allocation and a full copy of
everything read so far at every `read`, which becomes slow for long lines and
small buffer sizes (for example `BUFFER_SIZE=1`).

**Why a static variable?** `read` usually reads past the end of a line. The
extra bytes cannot be given back to the file descriptor, so they are kept in
the static list until the next call. Without `static`, the pointer would be
destroyed at the end of each call and the leftover would be lost.

Since there is only one list, interleaved reads from multiple file
descriptors are not supported (that is the bonus part).

## Resources

- The 42 `get_next_line` subject: function behavior, allowed external
  functions, compilation requirements, and README requirements.
- `read(2)`, `malloc(3)`, and `free(3)` manual pages.
- The 42 Norminette coding standard.

### AI usage

AI was used to explain concepts (static variables,
file descriptors and `read`)and  to review my code and point out bugs. It was also used to help write this README. I reviewed, tested and can explain all of the code.
