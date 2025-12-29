## Overview
A systems programming project that recreates a UNIX shell pipeline
('sort | uniq | wc -l') using POSIX process creation, pipes, and
file descriptor redirection in C.

## Key Concepts Demonstrated
- Process creation with 'fork'
- Inter-process communication using pipes
- File descriptor redirection with 'dup2'
- Program replacement using 'execlp'
- Process synchronization with 'waitpid'

## Summary
This project demonstrates how UNIX shells orchestrate multiple
processes and manage data flow at the operating system level.

## Equivalent shell command:
```sh
sort < Names.txt | uniq | wc -l
```

## How To Build and Run
```sh
gcc -o sortuniqwc sortuniqwc.c
```
```sh
./sortuniqwc < Names.txt
```
