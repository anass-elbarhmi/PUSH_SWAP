*This project has been created as part of the 42 curriculum by ael-barh, moslaoui.*

# Push_swap

## Description

Push_swap is a C project that sorts a list of integers in ascending order using two stacks, A and B, and a limited set of operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`). The goal is to produce a valid sequence of operations while keeping its length as small as possible.

The project uses singly linked lists, validates integer input and duplicates, and provides three sorting strategies plus an adaptive mode. An optional benchmark reports the initial disorder and operation counts. The bonus checker reads operations and verifies the final state.

## Contributions

- **ael-barh:** Argument parsing and validation, linked-list and stack management, Selection Sort, and Binary LSD Radix Sort.
- **moslaoui:** `ft_printf` implementation, core stack rotation and swap utilities, algorithm output helpers, and Medium Sort (K Sort).
- **Collaborative work:** All remaining parts of the project were developed and integrated together.

## Instructions

Compile from the project root:

```sh
make          # Build push_swap
make bonus    # Build checker
make clean    # Remove object files
make fclean   # Remove object files and executables
make re       # Rebuild push_swap
```

Run the program:

```sh
./push_swap 4 2 3 1
./push_swap --simple 4 2 3 1
./push_swap --medium 4 2 3 1
./push_swap --complex 4 2 3 1
./push_swap --adaptive 4 2 3 1
./push_swap --bench 4 2 3 1
./push_swap "4 2 3 1"
```

Adaptive mode is the default. The program prints sorting instructions to standard output; `--bench` prints statistics to standard error. Invalid inputs, including duplicate integers, produce `Error`.

Verify the result with the bonus checker:

```sh
./push_swap 4 2 3 1 | ./checker 4 2 3 1
```

The checker prints `OK` if A is sorted and B is empty, or `KO` otherwise.

## Algorithms

### Simple — Selection Sort (`--simple`)

The algorithm repeatedly finds the smallest value in A, uses `ra` or `rra` to bring it to the top by the shorter route, and pushes it to B. When only one element remains in A, it pushes all elements back. **Why:** This method is straightforward and suitable for small or nearly sorted inputs, but may require **O(n²) stack operations** in the worst case.

### Medium — K Sort / Chunk Sort (`--medium`)

Values are first assigned ranks from `0` to `n - 1`. A moving window of approximately `1.4 × √n` ranks determines which values can be pushed from A to B. Smaller ranks are pushed and rotated deeper into B; ranks inside the window are pushed directly; larger ranks are temporarily skipped with `ra`. Finally, the largest remaining rank in B is repeatedly brought to the top by the shorter rotation and pushed back to A. **Why:** The window avoids searching for one exact minimum at a time and balances rotations in A against the cost of retrieving values from B. It targets roughly **O(n√n) stack operations**, although this bound is not formally guaranteed by the implementation.

### Complex — Binary LSD Radix Sort (`--complex`)

Values are assigned ranks, then processed one binary bit at a time, starting with the least significant bit. For each pass, values with bit `0` are pushed to B and values with bit `1` are rotated in A; all values from B are then pushed back to A. These stable partitions build the sorted order across successive bit positions. **Why:** It offers predictable sorting-phase performance of **O(n log n) stack operations**, making it suitable for larger inputs.

### Adaptive (`--adaptive`, default)

The program calculates the proportion of inverted pairs (disorder) and selects Simple for disorder below `0.2`, Medium for disorder from `0.2` to below `0.5`, and Complex otherwise. **Why:** Different input patterns can benefit from different strategies. These thresholds are heuristics. Operation-count complexity is distinct from CPU time: rank assignment in the current implementation uses **O(n²) comparisons**.

## Resources

- [Linux `read(2)` manual](https://man7.org/linux/man-pages/man2/read.2.html) and [Linux `write(2)` manual](https://man7.org/linux/man-pages/man2/write.2.html) — system calls, file descriptors, and error handling.
- [The GNU Make Manual](https://www.gnu.org/software/make/manual/make.html) — compilation rules and build automation.
- [Radix Sort — GeeksforGeeks](https://www.geeksforgeeks.org/dsa/radix-sort/) — the principle of sorting by successive digits or bits.
- *The C Programming Language*, B. W. Kernighan and D. M. Ritchie — pointers, structures, and dynamic memory.

**Use of AI:** AI was used as a learning and debugging assistant to explain C concepts (pointers, memory, file descriptors), discuss sorting algorithms and complexity, and suggest tests and possible improvements for parsing, operations, and the checker.
