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

This implementation uses one static buffer and supports reading one file
descriptor at a time.

## Instructions

There is no Makefile in this project. Compile the source files together with
your own program that calls `get_next_line`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=n \
  main.c get_next_line.c get_next_line_utils.c -o example
```

`BUFFER_SIZE` controls how many bytes are requested in each `read` call. The
header defines a default value of `1`, so the `-D BUFFER_SIZE=n` option can be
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

The function keeps unread bytes between calls in a static character buffer.
When called, it first uses any saved bytes, then calls `read` in chunks of
`BUFFER_SIZE` bytes until it finds a newline or reaches EOF. The chunks are
appended to a dynamically allocated line buffer. Reading stops once a complete
line is available rather than reading the whole input in advance.

If a read chunk contains bytes after the first newline, those bytes are saved
for the next call. Before returning a line, the implementation truncates the
temporary buffer immediately after the newline, so the returned string contains
only one line. At EOF, any remaining bytes are returned as the final line; if
there are no remaining bytes, the function returns `NULL`.

This approach combines a fixed-size read buffer with a dynamically sized
line buffer: the read buffer bounds each system call, while the line buffer
can grow to hold lines longer than `BUFFER_SIZE`. The static saved buffer
preserves data that was read ahead beyond a newline. Since it is a single
buffer rather than per-file-descriptor state, interleaved reads from multiple
descriptors are outside the scope of this mandatory implementation.

## Resources

- The 42 `get_next_line` subject: function behavior, allowed external
  functions, compilation requirements, and README requirements.
- `read(2)`, `malloc(3)`, and `free(3)` manual pages.
- The 42 Norminette coding standard.

### AI usage

GitHub Copilot in VS Code was used to compare the implementation with the
subject, discuss edge cases, and help draft and revise this README. The
implementation was reviewed and tested in the project workspace. AI was used
as an aid, not as a substitute for understanding or being able to explain the
code. For small tipps CS50 was also used.
