# get_next_line

A C function that reads and returns one line at a time from a file descriptor.

## Description

`get_next_line` is a utility function that reads a file line by line, handling multiple file descriptors and managing memory efficiently. Each call returns the next complete line (including the newline character).

## Features

- Reads from any valid file descriptor
- Handles multiple file descriptors simultaneously
- Memory efficient with configurable buffer size
- Returns `NULL` when EOF is reached or on error

## Usage

```c
#include "get_next_line.h"

int main(void)
{
	int fd = open("file.txt", O_RDONLY);
	char *line;
	
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

## Compilation

```bash
gcc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c -o program
```

## Parameters

- `fd`: File descriptor to read from

## Return Value

- A line read from the file (with newline)
- `NULL` if EOF is reached or error occurs
