xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix
Version 6 (v6).  xv6 loosely follows the structure and style of v6,
but is implemented for a modern x86-based multiprocessor using ANSI C.

### Assignment 0 Solution: Hello World in xv6

Created hello.c with basic "Hello World!" functionality for xv6

Header files used:

1. `types.h` - Contains xv6's basic data types (like uint, ushort) that replace standard C types
2. `user.h` - Has the system call declarations (printf, exit, fork, etc.) - basically xv6's equivalent of stdio.h and other standard headers

Differences from Standard C:
1. `printf()` in xv6: Takes file descriptor as first argument (1 = stdout)
2. `exit()` is required - Learned this the hard way! Without it, my program crashed with a page fault because it kept executing random memory after main() returned.


Added to Makefile's UPROGS section:
`_hello\`

*Testing*
```bash
make clean
make
make qemu-nox
#In xv6 shell:
hello
```
![Hello World Running](./hello.png)

The code in the files that constitute xv6 is
Copyright 2006-2018 Frans Kaashoek, Robert Morris, and Russ Cox.