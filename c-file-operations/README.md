# C File Operations

Small Linux/POSIX examples for working with files and directories through C system calls.

| Source file | Demonstrates |
| --- | --- |
| `create_file_exclusive.c` | Create a new file, failing if it already exists. |
| `list_directory.c` | List directory entries and identify their file types. |
| `read_file_chunks.c` | Read a file in fixed-size chunks and write the bytes to standard output. |
| `read_file_buffer.c` | Read a regular file into a dynamically allocated buffer. |
| `create_sparse_file.c` | Create a sparse file with a requested size in MiB. |
| `append_timestamp.c` | Append the current local timestamp to a file. |
| `write_multiple_lines.c` | Write multiple command-line strings using `writev()`. |

Compile an example from this directory with:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -o list_directory list_directory.c
./list_directory .
```

The examples use POSIX interfaces such as `open()`, `read()`, `write()`, `lseek()`, `lstat()`, and `writev()`.
