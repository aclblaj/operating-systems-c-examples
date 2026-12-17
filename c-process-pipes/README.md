# Running Commands with `popen()`

These examples demonstrate the POSIX `popen()` and `pclose()` functions, which start a shell command and connect it to a C stream.

- `popen_read_command.c` runs `ls -l` and copies the command's output to standard output.
- `popen_write_command.c` sends text to `gzip`, which writes the compressed result to `text.gz` in the current working directory.

Compile from this directory with:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -o popen_read_command popen_read_command.c
cc -std=c11 -Wall -Wextra -Wpedantic -o popen_write_command popen_write_command.c
```

The examples use fixed command strings. Avoid building a `popen()` command by concatenating untrusted input, because the command is interpreted by a shell. The write example requires `gzip` to be installed.
