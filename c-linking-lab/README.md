# C function and library examples

This project demonstrates four ways to organize and link C functions. It uses `sum` and `product` in every runnable example. The additional library functions `average` and `divide` are declared in `arithmetic.h`; division by zero currently returns `0`.

## Build

Requires a C compiler, GNU Make, and `ar` (usually provided by the system's binutils).

```sh
make                 # build all examples
make inline          # functions defined in the same source file
make separate        # functions compiled from separate source files
make static          # link a static archive (.a)
make shared          # link a shared library (.so)
make clean
```

Executables are placed in `build/`:

| Target | Sources and linking |
| --- | --- |
| `build/demo_inline` | `demo_inline.c` contains both `main` and the arithmetic functions. |
| `build/demo_direct_link` | `demo_direct_link.c` is compiled with `arithmetic_basic.c` and `arithmetic_extra.c`. |
| `build/demo_static_library` | `demo_direct_link.c` links against the static library `build/libarithmetic.a`. |
| `build/demo_shared_library` | `demo_shared_library.c` links against `build/libarithmetic.so`. The executable looks for the library beside itself. |

Run an example with, for instance, `./build/demo_static_library`.

## Makefile parameters and options

| Parameter or option | Default / value in this Makefile | Meaning |
| --- | --- | --- |
| `CC` | `cc` | C compiler command. `?=` allows an environment or command-line setting to override the default. |
| `AR` | `ar` | Static archive tool. |
| `CPPFLAGS` | empty | Preprocessor options, such as `-Iinclude` or `-DNAME=value`. |
| `CFLAGS` | `-Wall -Wextra -Wpedantic -std=c11 -O2` | Compiler warnings, language standard, and optimization settings. |
| `BUILD_DIR` | `build` | Directory for generated object files, libraries, and executables. |
| `LIB_SOURCES` | `arithmetic_basic.c arithmetic_extra.c` | Source files that implement the arithmetic library. |
| `LIB_OBJECTS` | `build/arithmetic_basic.o build/arithmetic_extra.o` | Object files archived into the static library. |
| `-c` | library object files | Compile a source file to an object file without linking. |
| `-o <file>` | varies by target | Set the output file name. |
| `-fPIC` | shared library | Generate position-independent code for the shared library. |
| `-shared` | shared library | Produce a shared library (`.so`). |
| `ar rcs` | static library | Create or replace the archive and its symbol index. |
| `-Lbuild` | shared-library client | Add `build/` to the library search path. |
| `-larithmetic` | shared-library client | Link against the arithmetic library. |
| `-Wl,-rpath,'$ORIGIN'` | shared-library client | Set the runtime library search path to the executable's directory. `$$` escapes `$` for Make. |
| `$@` | automatic Make variable | The current rule's target path. |
| `$<` | automatic Make variable | The first prerequisite, commonly the source being compiled. |
| `$^` | automatic Make variable | All prerequisites, used here as inputs to `ar`. |
| `|` in prerequisites | order-only separator | Ensures the build directory exists without its timestamp triggering a rebuild. |
| `.PHONY` | `all clean inline separate static shared` | Marks command targets that do not represent files. |

Override compiler settings from the command line, for example: `make CFLAGS='-Wall -Wextra -std=c11 -g'`.

## File naming

The source file names describe their role: `demo_inline.c` contains functions inline, `demo_direct_link.c` is linked directly with function sources or the static archive, and `demo_shared_library.c` uses the shared library. `arithmetic_basic.c` and `arithmetic_extra.c` implement the functions declared in `arithmetic.h`. The static archive is named `libarithmetic.a`, following the usual Unix library naming convention.
