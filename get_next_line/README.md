*This project has been created as part of the 42 curriculum by haabdulr.*

# get_next_line

## Description

`get_next_line` is a C project that implements a function capable of reading a file descriptor one line at a time.

The function returns one line per call, including the newline character (`\n`) when present. When the end of the file is reached, it returns the remaining characters if any. It returns `NULL` when there is nothing left to read, when `fd < 0` or `BUFFER_SIZE <= 0`, or when an error occurs.

The project focuses on file descriptors, dynamic memory allocation, linked lists, static variables, and buffer management in C.

## Project Structure

- `get_next_line.h` — Header guard, includes (`<stdlib.h>`, `<sys/types.h>`, `<unistd.h>`), default `BUFFER_SIZE` (`42`), `t_node` (`s_node`) struct definition, and prototypes for `get_next_line()`, `found_newline()`, `get_last_node()`, `line_len_to_nl()`, `free_stash()`, and `append_node()`.
- `get_next_line.c` — Main `get_next_line()` function and static helpers: `read_to_stash()`, `extract_line()`, `make_rem_node()`, and `trim_stash()`.
- `get_next_line_utils.c` — Linked-list and buffer helpers: `found_newline()`, `get_last_node()`, `line_len_to_nl()`, `free_stash()`, and `append_node()`.

## How It Works

The implementation uses two static pointers—`stash` (head) and `tail`—to maintain a singly linked list of `t_node` chunks across calls:

1. **Input Validation:**
   `get_next_line()` rejects invalid inputs (`fd < 0` or `BUFFER_SIZE <= 0`) and returns `NULL` immediately.

2. **Reading into Stash:**
   `read_to_stash()` allocates a temporary `BUFFER_SIZE` buffer and loops while `!tail || !found_newline(*tail)`, reading with `read()` and appending each chunk via `append_node()`. On a read or allocation error, it frees the list and buffer via `free_stash()` and resets `stash` and `tail` to `NULL`.

3. **Extracting a Line:**
   `extract_line()` computes the length up to and including `\n` (or to the end of the list) using `line_len_to_nl()`, allocates the output string, and copies characters across the nodes in `stash`.

4. **Trimming Stash:**
   `trim_stash()` inspects the last node (`*tail`) for `\n`. If nothing remains after `\n`, it frees the list and resets `tail` to `NULL`; otherwise it builds a single remainder node with `make_rem_node()`, frees the old list via `free_stash()`, and updates `tail`.

5. **Returning the Line:**
   `get_next_line()` returns the extracted line (or frees `stash`/`tail` and returns `NULL` if `extract_line()` fails). On subsequent calls, buffered nodes are reused before issuing more `read()` calls.

## Compilation and Usage

Compile the project with your test `main.c` file and choose a `BUFFER_SIZE` value:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl_test

## Resources

- The official 42 Get Next Line subject.
- Linux manual pages: `read(2)`, `malloc(3)`, and `free(3)`.
- C programming documentation and 42 Norminette guidelines.

### AI Usage

AI tools were used to help clarify project requirements, review C memory-management edge cases, and draft documentation.

The linked-list design, implementation, compilation checks (`-Wall -Wextra -Werror`), and testing were done as part of the learning process.

## Algorithm Justification

A singly linked list of `t_node` chunks—tracked with static `stash` (head) and `tail` pointers—was chosen so `append_node()` can append `BUFFER_SIZE` reads without reallocating and copying the entire accumulated buffer on every chunk.

Reading in `BUFFER_SIZE` chunks and checking `found_newline(*tail)` avoids rescanning earlier nodes while keeping the implementation independent of buffer size.

After extracting a line, `trim_stash()` collapses any remaining bytes in `*tail` into a single `make_rem_node()` node and frees the prior chain with `free_stash()`, preventing unnecessary re-reads and keeping memory bounded between calls.