*This project has been created as part of the 42 curriculum by ael-barh, moslaoui.*

# Push_swap

[Read the subject (PDF)](resources/push_swap_subject.pdf)

**Sorting integers with two stacks, a restricted instruction set, and a focus on algorithmic complexity.**
?
`C` · `Algorithms` · `Linked Lists` · `Time & Space Complexity` · `Unix I/O` · `Makefile`

## Table of contents

1. [Description](#description)
2. [Learning objectives](#learning-objectives)
3. [Rules and available operations](#rules-and-available-operations)
4. [Instructions](#instructions)
5. [Architecture and execution flow](#architecture-and-execution-flow)
6. [Data structures and memory management](#data-structures-and-memory-management)
7. [Input parsing and validation](#input-parsing-and-validation)
8. [Algorithms and design choices](#algorithms-and-design-choices)
9. [Complexity analysis](#complexity-analysis)
10. [Benchmark and Unix file descriptors](#benchmark-and-unix-file-descriptors)
11. [Bonus: checker](#bonus-checker)
12. [Provided checkers and project subject](#provided-checkers-and-project-subject)
13. [Compilation and Makefile](#compilation-and-makefile)
14. [Testing and performance evaluation](#testing-and-performance-evaluation)
15. [Project structure](#project-structure)
16. [Implementation notes](#implementation-notes)
17. [Contributions](#contributions)
18. [Resources and use of AI](#resources-and-use-of-ai)

---

## Description

**Push_swap** is a 42/1337 algorithmic project in C. The program receives a sequence of **distinct integers**, initially stored in **stack A**, and must sort them in ascending order using only a restricted set of stack instructions and one auxiliary **stack B**.

Instead of printing the sorted numbers, `push_swap` **prints the operations needed to sort them**, one instruction per line. The central challenge is to make the sequence **correct** while using as **few stack operations as practical**.

This implementation includes:

- A **singly linked-list** representation for both stacks.
- Input parsing, signed-integer range validation, and duplicate detection.
- Three selectable algorithms: **Selection Sort**, **K Sort (moving-window Chunk Sort)**, and **Binary LSD Radix Sort**.
- An **adaptive strategy** that selects an algorithm using the input's disorder ratio.
- An optional **benchmark** that records operation counts and the chosen strategy.
- A separate **bonus checker** that reads operations and verifies the resulting stacks.
- A Makefile that builds `push_swap` and `checker` while reusing common object files.

### The problem in one picture

```text
Input arguments:  4 2 3 1

Initial state                 After a valid sorting sequence
  Stack A      Stack B          Stack A      Stack B
  TOP ↓        TOP ↓            TOP ↓        TOP ↓
  [4]          empty            [1]          empty
  [2]                           [2]
  [3]                           [3]
  [1]                           [4]

Output: a sequence of sa / pb / ra / ... instructions,
        NOT the final list of integers.
```

**Success condition:** Stack A contains every original integer in strictly ascending order, and stack B is empty.

## Learning objectives

The project exercises both theory and low-level implementation:

| Area | Practical skills developed |
| --- | --- |
| Data structures | Singly linked lists, stacks, pointer manipulation, maintaining size/top invariants |
| Algorithms | Selection, moving-window partitioning, rank normalization, binary radix sorting |
| Complexity | Big-O, best/worst-case reasoning, space complexity, operation-count vs CPU-time models |
| C programming | `struct`, `enum`, dynamic allocation, integer limits, bitwise operators, modular functions |
| Input safety | Argument parsing, duplicate checks, integer overflow prevention, cleanup on errors |
| Systems | `read`, `write`, file descriptors, EOF, pipes, standard output and standard error |
| Tooling | Compiler warnings, incremental builds, Makefile dependencies, command-line testing |
| Verification | Independent checker, correctness testing, operation counting and benchmark comparison |

---

## Rules and available operations

Only the following **11 operations** can modify the two stacks. In the table, *top* means the first element of the stack.

| Operation | Meaning |
| --- | --- |
| `sa` | Swap the first two elements of A. |
| `sb` | Swap the first two elements of B. |
| `ss` | Perform `sa` and `sb` together. |
| `pa` | Pop the top element of B and push it onto A. |
| `pb` | Pop the top element of A and push it onto B. |
| `ra` | Rotate A upward: first element moves to the bottom. |
| `rb` | Rotate B upward. |
| `rr` | Perform `ra` and `rb` together. |
| `rra` | Reverse-rotate A: last element moves to the top. |
| `rrb` | Reverse-rotate B. |
| `rrr` | Perform `rra` and `rrb` together. |

Example, with the **top on the left**:

```text
A = [3, 1, 2]      B = []

sa  → A = [1, 3, 2]
ra  → A = [3, 2, 1]
rra → A = [1, 3, 2]
pb  → A = [3, 2]       B = [1]
pa  → A = [1, 3, 2]    B = []
```

The combined operations (`ss`, `rr`, `rrr`) are **one Push_swap instruction each**, even though they can affect both stacks. An operation with insufficient elements has no useful stack effect; the implementation guards the corresponding low-level functions.

---

## Instructions

### Requirements

- A C compiler available as `cc` (for example GCC or Clang).
- GNU Make and a Unix-like shell/environment.
- Optional: `shuf`, `wc`, and a checker for randomized tests.

### Build

From the project root:

```sh
make          # Build the main executable: push_swap
make bonus    # Build the bonus executable: checker
make clean    # Remove all generated .o files
make fclean   # Remove .o files and both executables
make re       # Clean and rebuild push_swap (not checker)
```

Compilation uses `-Wall -Wextra -Werror`.

### Basic usage

```sh
./push_swap 4 2 3 1
./push_swap "4 2 3 1"               # A quoted, space-separated argument
./push_swap --simple 4 2 3 1
./push_swap --medium 4 2 3 1
./push_swap --complex 4 2 3 1
./push_swap --adaptive 4 2 3 1
./push_swap --medium --bench 4 2 3 1
```

| Option | Effect |
| --- | --- |
| No selector | Use adaptive mode by default. |
| `--simple` | Force Selection Sort. |
| `--medium` | Force K Sort / moving-window Chunk Sort. |
| `--complex` | Force Binary LSD Radix Sort. |
| `--adaptive` | Choose a strategy from the initial disorder. |
| `--bench` | Request diagnostic statistics after sorting. |

In this implementation, **flags are parsed before the number arguments**. `--bench` can be combined with a strategy selector. Once number parsing begins, later arguments are treated as numeric input.

**Important behavior:** A sorted input does not require any sorting operations. Invalid numbers, duplicates, and malformed inputs produce `Error` on standard error.

### Check a sorting sequence

```sh
make bonus
./push_swap 4 2 3 1 | ./checker 4 2 3 1
# Expected: OK
```

The pipe sends the first program's operation text to the checker's standard input. See [Bonus: checker](#bonus-checker) and [Benchmark and Unix file descriptors](#benchmark-and-unix-file-descriptors).

---

## Architecture and execution flow

The main program follows this sequence:

```text
                  Command-line arguments
                            |
                            v
               Parse flags and integer values
                            |
                Invalid? ---+---> stderr: Error
                            |
                            v
                  Create linked-list stack A
                            |
                            v
              Measure initial disorder (0..1)
                            |
                            v
                    Select algorithm
                /             |             \
         Selection          K Sort        LSD Radix
                \             |             /
                            v
                 Execute allowed operations
                            |
                  +---------+----------+
                  |                    |
                  v                    v
          stdout: instructions   stderr: benchmark
                                  (if requested)
                            |
                            v
                     Free allocated data
```

The roles are deliberately separated:

- **Parsing** builds a trustworthy stack of integers.
- **Algorithms** decide *which* operations to perform.
- **Operations** change stack links and print the corresponding instruction.
- **Benchmarking** counts operations without changing sorting decisions.
- **Checker** independently executes the printed instructions and checks the final state.

## Data structures and memory management

Two structures define the stack representation (`push_swap.h`):

```c
typedef struct s_node
{
    int             value;
    int             index;
    struct s_node   *next;
}   t_node;

typedef struct s_stack
{
    t_node  *top;
    int     size;
    int     op_count[12];
}   t_stack;
```

- `value` is the original integer supplied by the user.
- `index` is its zero-based **rank** after normalization, used by K Sort and Radix Sort.
- `next` links a node to the next element in the stack.
- `top` points to the first node, or `NULL` when empty.
- `size` tracks the current number of nodes.
- `op_count` stores counts for the 11 allowed instructions plus the total.

```text
Stack A (size = 3)

      top
       |
       v
   +-------+      +-------+      +-------+
   |  8    | ---> |  -2   | ---> |   5   | ---> NULL
   +-------+      +-------+      +-------+
```

### Why linked lists?

A singly linked list offers flexible storage and **O(1) pointer-level insertion/removal at the top**, without shifting an array. It also makes stack operations a practical exercise in pointer ownership and list invariants.

A trade-off is that **finding the last node or an arbitrary position requires traversal**. Consequently, a `ra` or `rra` that counts as *one Push_swap instruction* may still take **O(n) CPU work** in this implementation.

### Memory ownership

1. `create_stack()` allocates a stack structure and initializes its counters.
2. `create_node()` allocates one node per input integer.
3. `add_back()` preserves the original argument order; `add_front()` supports pushes.
4. `pa` and `pb` **move existing node pointers** between stacks; they do not allocate copies of integers.
5. `free_stack()` traverses remaining nodes and frees the stack structure.

A correct implementation preserves these invariants: `top == NULL` for an empty stack; `size` matches the number of reachable nodes; every node belongs to at most one stack; and a moved node is not freed twice.

---

## Input parsing and validation

The parser (`parsing/`) turns arguments into a linked-list stack before sorting begins.

**Flow:**

```text
argv → option parsing → split space-separated tokens
     → validate optional sign and digits
     → check 32-bit int range → reject duplicates
     → allocate node → append to stack A
```

The integer parser uses a wider intermediate (`long long`) and checks the next digit **before multiplying**, preventing overflow while converting to an `int`.

Examples:

```sh
./push_swap 7 -3 0 +12        # Valid distinct integers
./push_swap "7 -3 0 +12"      # Also accepted
./push_swap 4 2 4             # Error: duplicate value
./push_swap 2147483648        # Error: outside signed int range
./push_swap 3 abc 1           # Error: non-integer token
```

A failed parse releases the partially built stack rather than passing invalid data to the sorting algorithms. When no number arguments are provided at all, the main executable exits without printing instructions.

---

## Algorithms and design choices

### A shared idea: rank normalization

K Sort and Radix Sort first map the original integers to **ranks from `0` to `n - 1`**.

For example:

```text
Values:  [40, 10, 60, 20, 50, 30]
Ranks:   [ 3,  0,  5,  1,  4,  2]
```

The rank of a number is the count of input values smaller than it. Because duplicates are rejected, every rank is unique.

**Why it helps:** algorithms can reason about compact, consecutive nonnegative integers regardless of negative signs or large original values. The source code computes ranks with nested list traversals, requiring **O(n²) CPU comparisons**.

### 1. Simple — Selection Sort (`--simple`)

**Goal:** repeatedly extract the minimum from A with the shorter rotation direction.

**Workflow:**

1. Search stack A for the smallest value (`find_pos`).
2. Count the rotations needed to bring it to the top: `ra = pos - 1`, or `rra = size - pos + 1` for the implementation's **1-based position**.
3. Apply the cheaper direction; ties choose `ra`.
4. Move that minimum to B using `pb`.
5. Repeat until only one element remains in A.
6. Push every element from B back to A with `pa`.

**Why it works:** extracted minima arrive in B in increasing order, so the smallest ends up deeper in B. Pushing them back reverses that order, leaving A ascending.

**Why this choice:** easy to reason about, straightforward to debug, and a clear **O(n²)-class baseline**. Its downside is repeated minimum searches and rotations.

### 2. Medium — K Sort / Moving-Window Chunk Sort (`--medium`)

**Goal:** accept a range of ranks instead of searching for exactly one minimum, while arranging B so its large elements can be recovered efficiently.

This version uses:

```c
chunk_size = (ft_sqrt(n) * 14) / 10;
```

Here `ft_sqrt()` returns the **integer square root**. Therefore, the actual window parameter is `floor(14 * floor(sqrt(n)) / 10)`, not a floating-point calculation.

For `n = 5`, `ft_sqrt(5) = 2`, so `chunk_size = (2 * 14) / 10 = 2`.

**Phase A — distribute values from A to B:**

```text
pushed = 0

while A is not empty:
    rank = A.top.index

    if rank <= pushed:
        pb
        rb if B has more than one element
        pushed++
    else if rank <= pushed + chunk_size:
        pb
        pushed++
    else:
        ra
```

**The moving window:** `pushed` is the number of elements already transferred to B. Every successful `pb` increments it, so `pushed + chunk_size` grows and larger ranks gradually become eligible. `ra` only rotates A; it does **not** advance the window.

- **Lower-ranked values** are pushed then rotated toward the lower part of B with `rb`.
- **Values inside the upper accepted range** are pushed directly onto B.
- **Values above the accepted range** are postponed with `ra`.

**Phase B — reconstruct A:**

1. Find the position of the **maximum remaining rank in B**.
2. Use `rb` or `rrb`, whichever reaches it in fewer rotations.
3. Use `pa` to put that maximum on top of A.
4. Repeat until B becomes empty.

Pushing values back in **descending** order builds A in **ascending** order because each `pa` inserts at the top.

**Worked example (top on the left):**

```text
Initial values:       A = [6, 3, 2, 4, 9]    B = []
Normalized ranks:     A = [3, 1, 0, 2, 4]
chunk_size = 2

After distribution:   A = []                 B = [9, 3, 2, 4, 6]
After reconstruction: A = [2, 3, 4, 6, 9]    B = []
```

For this exact input, the current Medium Sort implementation emits **16 instructions**.

**Why this choice:** the adjustable window balances extra rotations in A against the effort of retrieving values from B. The factor `1.4` is a **tunable heuristic**, not a mathematical requirement. This design targets the subject's **O(n√n) operation-count regime**, but that worst-case upper bound has **not been formally established for this specific implementation**.

### 3. Complex — Binary LSD Radix Sort (`--complex`)

**Goal:** sort ranked integers one bit at a time, from the **least significant bit (LSB)** upward.

After normalization, all ranks lie in `[0, n - 1]`. The algorithm calculates the number of bits required for the maximum rank:

```c
max_bits = 0;
while (((size - 1) >> max_bits) != 0)
    max_bits++;
```

Then, for each bit position `i`:

1. Examine the top of A exactly `n` times.
2. If `(A.top.index >> i) & 1` is **1**, apply `ra`.
3. If the bit is **0**, apply `pb`.
4. Once the pass finishes, move everything in B back to A using `pa`.
5. Continue with the next bit until all significant bits have been processed.

```text
For each bit i = 0, 1, 2, ...:
    Repeat n times:
        bit 1 → ra    (keep rank in A)
        bit 0 → pb    (temporarily move rank to B)
    Restore B → A using pa
```

**Why it works:** each pass stably groups values by the current bit while retaining ordering established by less-significant bits. The repeated `pb` / `pa` sequence preserves the order of the zero-bit group, and rotations preserve the one-bit group's order.

**Why this choice:** predictable **O(n log n) Push_swap instructions** for the sorting passes, unlike strategies whose rotation counts depend heavily on input arrangement. The preprocessing step that assigns ranks is **O(n²) CPU time** in this codebase, so the complete C implementation should **not** be described as O(n log n) wall-clock work.

### 4. Adaptive — Disorder-Based Selection (`--adaptive`, default)

Instead of blindly choosing a fixed algorithm, the program first measures how far the input is from sorted order.

For every pair of positions `(i, j)` with `i < j`, a pair counts as an **inversion** if `a[i] > a[j]`.

For `n >= 2`:

```text
                 number of inverted pairs
  disorder  =  --------------------------------
                    n × (n - 1) / 2
```

The result is between **0** (already ascending) and **1** (strictly descending).

Example: `[3, 1, 2]` has two inverted pairs — `(3,1)` and `(3,2)` — out of three total pairs, giving `2/3 ≈ 0.667`.

The implementation makes these choices:

| Initial disorder | Algorithm selected | Intended operation-count class |
| --- | --- | --- |
| `0 ≤ disorder < 0.20` | Selection Sort | O(n²) |
| `0.20 ≤ disorder < 0.50` | K Sort | Target O(n√n) |
| `0.50 ≤ disorder ≤ 1` | Binary LSD Radix Sort | O(n log n) sorting phase |

The threshold comparisons are performed in `algorithms/algo_selector.c`. They are **design heuristics** matching the project's required regimes, not a promise that the chosen method always produces the fewest instructions. Disorder is measured **before any stack operation**.

---

## Complexity analysis

### Two different meanings of "cost"

Push_swap has a special evaluation model:

1. **Push_swap operation count** — how many legal instructions (`pa`, `ra`, etc.) the program emits. This is the primary project performance metric.
2. **CPU time** — how much actual computation the C implementation performs, including linked-list traversal, inversion counting, rank assignment, and searches.

**These are not interchangeable.** For example, `ra` is one Push_swap instruction, but a singly linked-list rotation may traverse up to `n` nodes to locate the tail.

| Component | Main cost / complexity | Notes |
| --- | --- | --- |
| `is_sorted` | O(n) CPU | One pass through adjacent nodes. |
| `disorder` | O(n²) CPU | Tests all pairs; emits no sorting operations. |
| `assign_index` | O(n²) CPU | Compares each node with every other node. |
| Selection Sort | O(n²) Push_swap operations | Repeated minimum extraction and shortest-direction rotations. |
| K Sort | O(n√n) **design target** | Practical moving-window approach; no proven bound supplied for this exact variant. |
| Binary LSD Radix | O(n log n) Push_swap operations for sorting | Roughly log₂(n) bit passes, each processing n ranks. |
| Stack-node storage | O(n) total memory | One node per input integer; nodes are moved, not duplicated. |
| Extra temporary sorting storage | O(1) beyond the existing nodes | The auxiliary stack holds pointers to the same nodes. |

**Performance versus correctness:** an algorithm can be correct and still use too many instructions. Conversely, a short operation sequence is useful only if the independent checker verifies it.

### Performance targets from the project subject

| Random input size | Passing threshold | Good performance | Excellent performance |
| --- | ---: | ---: | ---: |
| 100 integers | Fewer than 2,000 ops | Fewer than 1,500 | Fewer than 700 |
| 500 integers | Fewer than 12,000 ops | Fewer than 8,000 | Fewer than 5,500 |

These are **evaluation targets**, not measured results or claimed achievements for this repository. Always test on multiple random permutations and compare the average and worst observed operation counts.

---

## Benchmark and Unix file descriptors

The optional `--bench` flag enables reporting from `Benchmark/bench_display.c`:

- Initial disorder percentage (two decimal places intended).
- Selected algorithm and its advertised complexity class.
- Total number of executed stack instructions.
- Per-operation counts for `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`.

### Why different output streams?

Every Unix process normally has three standard file descriptors:

| Descriptor | Name | Role in this project |
| --- | --- | --- |
| `0` | `stdin` | Checker reads operation lines from here. |
| `1` | `stdout` | Push_swap emits machine-readable sorting instructions. |
| `2` | `stderr` | Benchmark diagnostics and errors belong here. |

The design uses `ft_printf(...)` for normal operation output and `ft_dprintf(2, ...)` for benchmark information. This separation matters because a pipe (`|`) normally forwards **only standard output** to the next process.

```text
             push_swap
            /         \
   stdout (fd 1)     stderr (fd 2)
         |                 |
       pipe            terminal / log
         |
   stdin (fd 0)
         |
       checker
         |
   stdout (fd 1) → OK / KO
```

Useful shell redirections:

```sh
./push_swap --medium 6 3 2 4 9 > operations.txt
./checker 6 3 2 4 9 < operations.txt

# Capture normal output and diagnostics separately:
./push_swap --medium --bench 6 3 2 4 9 > operations.txt 2> benchmark.txt
```

> **Known issue in the inspected source snapshot:** `ft_printf/ft_print_float.c` writes the decimal point with `write(1, ".", 1)` instead of `write(fd, ".", 1)`. As a result, `--bench` currently leaks a `.` into stdout and the printed percentage can lose its decimal separator. Fix that line **before relying on benchmark-enabled pipes or redirects**. The examples without `--bench` are unaffected.

---

## Bonus: checker

The separate `checker` executable **does not generate sorting instructions**. Instead, it checks an existing sequence.

**Execution flow:**

1. Parse the same initial integers into stack A; create empty stack B.
2. Read operation text from **standard input** using `read(0, &c, 1)` (one byte at a time).
3. Accumulate characters until a newline completes an instruction.
4. Validate the instruction name against the allowed operations.
5. Execute it with `silent = 1` to prevent the checker from printing the operation again.
6. At end-of-file (EOF), verify that **A is sorted** and **B is empty**.
7. Print `OK` when both conditions hold, `KO` otherwise; malformed instructions produce `Error` on stderr.

The input reader uses a four-byte buffer, enough for a three-character operation (`rrr`) plus its terminating `\0`. An instruction is expected to end with a newline.

### Example tests

```sh
# Correct sequence generated by the program:
./push_swap 3 2 1 | ./checker 3 2 1
# OK

# A valid instruction that does not sort these numbers:
printf 'sa\n' | ./checker 3 2 1
# KO

# Invalid instruction name:
printf 'invalid\n' | ./checker 3 2 1
# Error (stderr)
```

The checker also illustrates an important Unix concept: **the producing and consuming programs need not call each other's functions**. They exchange plain text through standard streams connected by the shell.

---

## Provided checkers and project subject

The repository can also include **precompiled reference/checking tools** and a copy of the **Push_swap subject (PDF)**. These are supporting resources, separate from the `checker` program built from this project's own C source with `make bonus`.

| File | Platform / purpose | Link |
| --- | --- | --- |
| `checker_linux` | Precompiled Linux checker (**x86-64**) | [View/download](resources/checker_linux) |
| `fedora_checker` | Additional precompiled Linux checker (**x86-64**), supplied for Fedora | [View/download](resources/fedora_checker) |
| `checker_Mac` | Precompiled macOS checker (**Intel x86-64**; not a native Apple Silicon binary) | [View/download](resources/checker_Mac) |
| `push_swap_subject.pdf` | Project statement, mandatory requirements, strategy and benchmark specifications, and bonus-checker rules | [Read the subject (PDF)](resources/push_swap_subject.pdf) |

### Running a provided checker

From the **project root**, first build `push_swap` and give the checker the executable permission it needs:

```sh
make
chmod +x resources/checker_linux resources/fedora_checker

# Linux (x86-64): compare the generated instructions with the provided checker
./push_swap --complex 4 67 3 87 23 | ./resources/checker_linux 4 67 3 87 23
# Expected: OK

# Fedora (x86-64): same idea with the second provided Linux checker
./push_swap --medium 6 3 2 4 9 | ./resources/fedora_checker 6 3 2 4 9
# Expected: OK
```

For **Intel macOS**, use the macOS executable instead:

```sh
chmod +x resources/checker_Mac
./push_swap --adaptive 4 67 3 87 23 | ./resources/checker_Mac 4 67 3 87 23
# Expected: OK
```

The binaries above were identified by their executable formats; **these sample results are expectations, not a claim that the provided binaries have been run or independently validated here**. Use the file built by `make bonus` (`./checker`) for testing *your own checker implementation*. External checker binaries are optional cross-checks and may be incompatible with a different CPU architecture or operating system. The macOS file targets Intel x86-64; Apple Silicon may need compatibility support such as Rosetta 2.

**Important:** The Markdown links above assume this directory layout exists **in your Git repository**:

```text
README.md
resources/
├── checker_linux
├── fedora_checker
├── checker_Mac
└── push_swap_subject.pdf
```

If you download this README alone, the relative links will work **only after you add those four files at the paths shown**. The supplied ZIP bundle includes the README and resources together. If you use a different layout, adjust the paths accordingly. Check your campus submission rules before committing optional precompiled binaries to an evaluated repository.

---

## Compilation and Makefile

The Makefile separates files according to which executable needs them:

```text
COMMON_SRCS → COMMON_OBJS ───┬──→ push_swap
                             │       ↑
PUSH_SRCS   → PUSH_OBJS ─────┘       │
                             │       (link)
                             └──→ checker
                                    ↑
BONUS_SRCS  → BONUS_OBJS ───────────┘
```

Shared object files are **compiled once when unchanged** and reused when linking the two programs.

Key rules from the implementation:

```makefile
all: $(NAME)

$(NAME): $(COMMON_OBJS) $(PUSH_OBJS)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(PUSH_OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(COMMON_OBJS) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

$(BONUS_OBJS): bonus/checker.h
```

### What happens during `make bonus`?

1. Make reads the Makefile and selects target `bonus`.
2. `bonus` requires `checker`.
3. `checker` requires `COMMON_OBJS` and `BONUS_OBJS`.
4. Make finds each object's prerequisites and applicable compilation recipe.
5. Bonus objects have **an additional dependency on `bonus/checker.h`**.
6. Missing or outdated `.o` files are compiled.
7. When every required object is ready, the linker produces `checker`.

The header dependencies tell **Make when to recompile**. Inside compilation, the C **preprocessor** handles `#include` and supplies declarations/types from the header to the compiler. `-I.` adds the project root to the compiler's header search paths.

This is an **incremental build**: changing `bonus/checker_read.c` normally recompiles only `bonus/checker_read.o` and then relinks `checker`, rather than rebuilding every `.c` file.

---

## Testing and performance evaluation

### Correctness checklist

Test at least the following cases:

- Empty invocation and a single integer.
- Already sorted integers (no operations expected).
- Reverse-sorted input.
- Negative numbers, zero, and `INT_MIN` / `INT_MAX`.
- Duplicate values, non-numeric tokens, empty arguments, and out-of-range values.
- Small permutations where you can verify every operation manually.
- Larger random permutations, verified by the checker.
- Every selector: `--simple`, `--medium`, `--complex`, and `--adaptive`.

### Count operations

```sh
./push_swap --medium 6 3 2 4 9 | wc -l
# 16  (for this source version and input)
```

### Test random inputs (Bash)

```bash
ARGS="$(shuf -i 1-1000 -n 100 | tr '\n' ' ')"
./push_swap --complex $ARGS | ./checker $ARGS
./push_swap --complex $ARGS | wc -l
```

### Test random inputs (Fish shell)

```fish
set -l args (shuf -i 1-1000 -n 100)
./push_swap --complex $args | ./checker $args
./push_swap --complex $args | wc -l
```

Use the **same arguments** for the producer and checker. Run many independent random trials before drawing conclusions about a strategy's performance.

### Verified small example

The checked source snapshot was successfully built with `make` and `make bonus`. For the input `6 3 2 4 9`, each forced strategy was piped into the project's own checker:

| Strategy | Instructions in this test | Checker result |
| --- | ---: | --- |
| `--simple` | 12 | `OK` |
| `--medium` | 16 | `OK` |
| `--complex` | 25 | `OK` |
| `--adaptive` | 16 | `OK` |

These are **single-input observations**, not averages or performance guarantees.

---

## Project structure

```text
.
├── Makefile
├── push_swap.h
├── main.c
├── algorithms/
│   ├── algo_selector.c       # Explicit/adaptive strategy choice
│   ├── algo_printer.c        # Benchmark strategy label
│   ├── disorder.c            # Inversion ratio
│   ├── is_sorted.c
│   ├── simple_sort.c         # Selection Sort
│   ├── medium_sort.c         # K Sort / moving-window chunks
│   └── complex_sort.c        # Binary LSD Radix Sort
├── parsing/
│   ├── parse_to_stack.c
│   ├── parse_argument.c
│   ├── parse_integer.c
│   └── has_duplicate.c
├── stack_node/               # Linked-list and stack allocation/helpers
├── operations/               # The 11 stack operations and shared primitives
├── error_handling/           # Split, string, cleanup, and sqrt helpers
├── ft_printf/                # Custom formatted output, including fd-aware output
├── Benchmark/
│   └── bench_display.c
├── resources/                # Optional reference checkers and subject PDF
│   ├── checker_linux
│   ├── fedora_checker
│   ├── checker_Mac
│   └── push_swap_subject.pdf
└── bonus/
    ├── checker.h
    ├── checker.c
    ├── checker_read.c
    ├── checker_execute.c
    └── checker_parse.c
```

---

## Implementation notes

The code illustrates several design trade-offs worth understanding during a 42 evaluation:

- **Operation count is not CPU time.** Linked-list traversal and rank/disorder computation are additional costs not represented by the number of emitted commands.
- **Window size is empirical.** The `1.4 × √n` idea is implemented with integer arithmetic; other factors may perform differently for a given dataset.
- **Adaptive selection uses inversion ratio, not stack size.** An explicit `--simple`, `--medium`, or `--complex` selector forces that strategy regardless of disorder.
- **Benchmark stream correctness matters.** See the documented decimal-point output issue above before combining `--bench` with a checker pipe.
- **Performance classes must be justified carefully.** Selection and Radix have clear operation-count arguments; the K Sort target should not be presented as a mathematically proven worst-case bound without additional analysis.
- **A successful build does not prove correctness.** Sorting validity, output format, corner cases, and memory safety require separate tests.

---

## Contributions

This project was developed collaboratively:

| Contributor | Primary responsibilities |
| --- | --- |
| **ael-barh** | Argument parsing and validation; linked-list and stack management; Selection Sort; Binary LSD Radix Sort. |
| **moslaoui** | `ft_printf` implementation; core stack rotation and swap utilities; algorithm output helpers; Medium Sort (K Sort). |
| **Both contributors** | All remaining parts, integration, debugging, verification, and overall project development. |

---

## Resources

### Technical references

- [GNU Make Manual](https://www.gnu.org/software/make/manual/make.html) — rules, dependencies, automatic variables, pattern rules, and incremental builds.
- [Linux `read(2)`](https://man7.org/linux/man-pages/man2/read.2.html) and [Linux `write(2)`](https://man7.org/linux/man-pages/man2/write.2.html) — system calls, file descriptors, return values, and EOF behavior.
- [Linux `pipe(7)`](https://man7.org/linux/man-pages/man7/pipe.7.html) — communication between processes through pipes.
- [Radix Sort — GeeksforGeeks](https://www.geeksforgeeks.org/dsa/radix-sort/) — the principle behind sorting by successive digits/bits.
- *The C Programming Language* — Brian W. Kernighan and Dennis M. Ritchie; core C, pointers, structures, and dynamic memory.
- **[The 42 Push_swap subject (PDF)](resources/push_swap_subject.pdf)** — project constraints, required algorithm regimes, benchmark format, and evaluation targets.

