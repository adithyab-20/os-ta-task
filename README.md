xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix
Version 6 (v6).  xv6 loosely follows the structure and style of v6,
but is implemented for a modern x86-based multiprocessor using ANSI C.

### Assignment 1 Solution: Unix tail command in xv6

Implemented the Unix `tail` command with full functionality including file input, stdin support, and pipe compatibility.

**Core Features Implemented:**
1. Default behavior: `tail filename` prints last 10 lines
2. Line count specification: `tail -n NUM filename` 
3. Shorthand syntax: `tail -NUM filename`
4. Standard input: `tail` reads from stdin
5. Pipe compatibility: Works in command pipelines
6. Multiple file support: `tail file1 file2` with headers
7. Comprehensive error handling for invalid inputs and missing files according to requirements in assignment

**Algorithm: Circular Buffer Approach**

Used a circular buffer implementation to efficiently handle files of any size with constant memory usage:
- Fixed 2D array `lines[MAX_LINES][MAX_LINE_LENGTH]` stores up to 1024 lines
- Circular indexing with wraparound automatically maintains the last N lines
- Always shows the actual last N lines, regardless of input file size

**Header files used:**
1. `types.h` - xv6's basic data types (uint, int, etc.)
2. `stat.h` - File status structures for file operations
3. `user.h` - System call declarations (printf, read, open, close, exit)
4. `fcntl.h` - File control constants

**Error Handling Implemented:**
- Invalid flag usage: `tail -n` without number
- Invalid numbers: `tail -n abc file`, `tail -0 file`
- File not found: `tail nonexistent_file`
- Proper error message format: `tail: error description`
- All errors written to stderr with `printf(2, ...)`

**Added to Makefile's UPROGS section:**
`_tail\`

**Testing**

```bash
make clean
make
make qemu-nox
```

*Figure 1: Tail Default Behaviour*

![Tail Default Behaviour](./images/tail_default.png)


*Figure 2: Tail Test Cases*

![Tail Test Cases](./images/tail_test_cases.png)


*Figure 3: Tail Stdin Input*

![Tail Stdin Input](./images/tail_stdin.png)


*Figure 4: Tail Error Handling*

![Tail Error Handling](./images/tail_error_handling.png)


*Figure 5: Tail Edge Cases*

![Tail Edge Cases](./images/tail_edge_cases.png)


*Figure 6: Tail Multiple Files*

![Tail Multiple Files](./images/tail_multiple_files.png)


To test the assumption that input files can be of any size, I created a testbig program that prints to stdout a default of 2000 lines (> 1024 line buffer capacity):

*Figure 7: Tail can handle input file of any size*

![Tail Circular Buffer](./images/tail_cbuffer.png)


### Assignment 0 Solution: Hello World in xv6

Created hello.c with basic "Hello World!" functionality for xv6

**Header files used:**

1. `types.h` - Contains xv6's basic data types (like uint, ushort) that replace standard C types
2. `user.h` - Has the system call declarations (printf, exit, fork, etc.) - basically xv6's equivalent of stdio.h and other standard headers

**Differences from Standard C:**
1. `printf()` in xv6: Takes file descriptor as first argument (1 = stdout)
2. `exit()` is required - Learned this the hard way! Without it, my program crashed with a page fault because it kept executing random memory after main() returned.


**Added to Makefile's UPROGS section:**
`_hello\`

**Testing**
```bash
make clean
make
make qemu-nox
#In xv6 shell:
hello
```
![Hello World Running](./images/hello.png)

The code in the files that constitute xv6 is
Copyright 2006-2018 Frans Kaashoek, Robert Morris, and Russ Cox.