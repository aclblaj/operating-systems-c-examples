# C Programming Examples

This repository contains small C examples arranged from basic language and file operations to memory management, process control, and library linking. The examples target Linux/POSIX interfaces where noted.

## Build everything

Requirements: a C compiler, GNU Make, `ar`, and (for the compression example) `gzip` at run time.

```sh
make          # build every example
make clean    # remove generated build directories and libraries
```

Each group can also be built separately with `make hello`, `make file-operations`, `make memory-allocation`, `make process-pipes`, `make system-command`, `make process-forking`, or `make linking-lab`.

## Examples, in learning order

| Stage | Directory / example | What it demonstrates |
| --- | --- | --- |
| 1. First program | `c-hello/hello.c` | A minimal C program and standard output. |
| 2. File basics | `c-file-operations/create_file_exclusive.c` | Create a file only if it does not already exist. |
|  | `c-file-operations/read_file_chunks.c` | Read file contents in fixed-size chunks. |
|  | `c-file-operations/read_file_buffer.c` | Read a regular file into dynamically allocated memory. |
|  | `c-file-operations/append_timestamp.c` | Append a timestamp to a file. |
|  | `c-file-operations/write_multiple_lines.c` | Write several strings using `writev()`. |
|  | `c-file-operations/list_directory.c` | Enumerate directory entries and identify file types. |
|  | `c-file-operations/create_sparse_file.c` | Create a sparse file of a requested size. |
| 3. Dynamic memory | `c-memory-allocation/matrix_calloc.c` | Allocate and free a matrix with `calloc()`. |
|  | `c-memory-allocation/array_realloc.c` | Resize an array safely with `realloc()`. |
|  | `c-memory-allocation/linked_list_malloc.c` | Allocate, remove, and free linked-list nodes. |
|  | `c-memory-allocation/student_linked_list.c` | Manage student records in a linked list. |
| 4. Processes and pipes | `c-process-pipes/popen_read_command.c` | Read the output of a command with `popen()`. |
|  | `c-process-pipes/popen_write_command.c` | Send input to `gzip` through a `popen()` stream. |
|  | `c-system-command/ex-system.c` | Run a fixed shell command with `system()`. |
|  | `c-process-forking/fork_three_times.c` | Observe process creation across three `fork()` calls. |
|  | `c-process-forking/fork_parent_child.c` | Distinguish parent and child after `fork()`. |
|  | `c-process-forking/fork_parent.c`, `child_sleep.c`, `child_cpu_work.c` | Start child programs, observe their work, and wait for them. |
|  | `c-process-forking/send_signal.c` | Send a signal to a process by PID. |
| 5. Separate compilation and libraries | `c-linking-lab/demo_inline.c` | Define functions and `main()` in one source file. |
|  | `c-linking-lab/demo_direct_link.c` | Compile and link multiple source files directly. |
|  | `c-linking-lab/Makefile` targets `static` and `shared` | Build and use static (`.a`) and shared (`.so`) libraries. |

Most standalone executables are created in their directory's `build/` folder. The linking lab has its own build instructions in [c-linking-lab/README.md](c-linking-lab/README.md). For the fork parent example, run it from `c-process-forking` so its relative child executable paths resolve:

```sh
cd c-process-forking
./build/fork_parent
```

The `popen()` examples use fixed command strings. Do not construct shell commands by concatenating untrusted input.
