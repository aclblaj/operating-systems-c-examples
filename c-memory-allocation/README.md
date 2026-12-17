# Memory Allocation in C on Linux

**Costel Aldea**

This directory contains examples of dynamic memory allocation in C using `malloc()`, `calloc()`, `realloc()`, and `free()` from `<stdlib.h>`.

## Allocation functions

- `malloc(size)` allocates `size` bytes. The memory contents are uninitialized.
- `calloc(count, size)` allocates space for `count` elements of `size` bytes each and initializes all bytes to zero.
- `realloc(ptr, new_size)` resizes the block referenced by `ptr`. The block may move, so store the result in a temporary pointer until the call succeeds.
- `free(ptr)` releases a dynamically allocated block. Do not dereference the pointer after the call.

Check the result of every allocation. To release an array of pointers, free each row first, then free the array of row pointers. For a linked list, free each node exactly once.

## Examples

- `matrix_calloc.c` allocates a matrix of integers and reads its values from standard input.
- `linked_list_malloc.c` builds a singly linked list, deletes elements, and frees the list.
- `student_linked_list.c` manages student records in a linked list, including searching, updating, deleting, and cleanup.
- `array_realloc.c` dynamically resizes an integer array.

Compile each example separately, for example:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -o matrix_calloc matrix_calloc.c
./matrix_calloc
```
