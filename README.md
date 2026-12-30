*This project has been created as part of the 42 curriculum by oayache, mhmichi.*

# Description
## Brief overview
This project is a highly straight forward algorithm project: Given a set of integer values, 2 stacks, and a set of operations to manipulate both stacks, sort the set of integers.
## Goal
The goal of this project is to make us discover algorithmic complexity in a very concrete way. As sorting numbers and sorting numbers *fast* are totally different things.
## How should it work
We have two stacks, `a` and `b`, that can be manipulated using the following operations:
- `sa`  : Swap the first two elements at the top of stack `a`. Do nothing if there is only one or no elements.
- `sb`  : Swap the first two elements at the top of stack `b`. Do nothing if there is only one or no elements.
- `ss`  : `sa` and `sb` at the same time.
- `pa`  : Take the first element at the top of `b` and put it at the top of `a`. Do nothing if `b` is empty.
- `pb`  : Take the first element at the top of `a` and put it at the top of `b`. Do nothing if `a` is empty.
- `ra`  : Shift up all elements of stack `a` by one. The first element becomes the last one.
- `rb`  : Shift up all elements of stack `b` by one. The first element becomes the last one.
- `rr`  : `ra` and `rb` at the same time.
- `rra` : Shift down all elements of stack `a` by one. The last element becomes the first one.
- `rrb` : Shift down all elements of stack `b` by one. The last element becomes the first one.
- `rrr` : `rra` and `rrb` at the same time.

And we must implement 4 different strategies to sort them:
- Simple: sort stack `a` using an **$\mathcal{O}(n^2)$** algorithm.
- Medium: sort stack `a` using an **$\mathcal{O}(n\sqrt{n})$** algorithm.
- Complex: sort stack `a` using an **$\mathcal{O}(n \log n)$** algorithm.
- Adaptive: choose a strategy based on the disorder value.

Disorder is measured using the provided algorithm:
```
function compute_disorder(stack a):
  mistakes = 0
  total_pairs = 0
  for i from 0 to size(a)-1:
    for j from i+1 to size(a)-1:
      total_pairs += 1
      if a[i] > a[j]:
        mistakes += 1
  return mistakes / total_pairs
```
The set of integer values and strategy selected are going to be provided for the program as command line arguments.

## Algorithms chosen
### Selection sort — $\mathcal{O}(n^2)$
Implemented in `simple.c`. Repeatedly locates the minimum value in stack `a`, rotates it to the top using the shorter direction (`ra` or `rra`), and pushes it to stack `b` with `pb`. In adaptive mode, it leaves the 3 largest elements in stack `a`, sorts them with `sort_small_stack`, and pushes everything back with `pa`.

*Why it was chosen:* It was recommended by peers and is one of the simplest $\mathcal{O}(n^2)$ sorting algorithms to implement cleanly with two stacks, while still performing well on very small or nearly sorted inputs.

### Chunk-based sort — $\mathcal{O}(n\sqrt{n})$
Implemented in `medium.c`. Splits the ranked elements (`0` to `n - 1`) into $\lceil\sqrt{n}\rceil$ chunks, pushes each chunk from stack `a` to stack `b` (`pb`/`ra`), then repeatedly locates the maximum value in stack `b`, rotates it to the top (`rb`/`rrb`), and pushes it back to stack `a` (`pa`).

*Why it was chosen:* Suggested by peers as the most straightforward way to hit $\mathcal{O}(n\sqrt{n})$ on `push_swap` without complicated heuristics—rank-based chunking maps naturally onto stack rotations and pushes.

### Radix sort — $\mathcal{O}(n \log n)$
Implemented in `complex.c`. Uses binary LSD radix sort on each element's normalized rank (`0` to `n - 1`). For each bit position from least significant to most significant, elements with bit `1` are rotated in `a` (`ra`) and elements with bit `0` are pushed to `b` (`pb`), then all elements in `b` are pushed back to `a` (`pa`).

*Why it was chosen:* Recommended by peers because binary radix sort on normalized ranks is remarkably simple, predictable, and easy to debug compared to other $\mathcal{O}(n \log n)$ algorithms on two stacks.

### Adaptive mode
Default strategy when no flag is specified. Chooses the algorithm based on stack size and initial disorder:
- `size <= 3`: direct small-stack sort (`sort_small_stack`)
- `disorder < 0.2` or `size <= 5`: Selection sort (`simple_sort`)
- `disorder < 0.5`: Chunk-based sort (`medium_sort`)
- `disorder >= 0.5`: Radix sort (`complex_sort`)

## Collaborators contributions
Both collaborators contributed meaningfully to the project. Everything was done by us, so we understand every line of our code.
- Parser: `both`
- Operations: `both`
- Stack implementation: `oayache`
- Checker: `both`
- Bench: `mhmichi`
- Algorithms: `both`
- Everything else: `both`

# Instructions
## Compilation
This project includes a `Makefile` with the following targets:
- `make` or `make all`: compiles the `push_swap` program.
- `make bonus`: compiles the `checker` program.
- `make clean`: removes all object files.
- `make fclean`: runs `clean` and removes the `push_swap` and `checker` binaries.
- `make re`: runs `fclean` followed by `all`.

## Usage
```bash
./push_swap <set of integers> [flags]
```
*Note: Argument order does not matter as long as all arguments are valid. Quoted space-separated lists of integers are also supported (e.g., `./push_swap "3 2 1"`).*

### Flags
| Flag | Description |
| --- | --- |
| `--simple` | Force Selection sort ($\mathcal{O}(n^2)$). |
| `--medium` | Force Chunk-based sort ($\mathcal{O}(n\sqrt{n})$). |
| `--complex` | Force Radix sort ($\mathcal{O}(n \log n)$). |
| `--adaptive` | Automatically select the strategy based on disorder and size (default). |
| `--bench` | Print disorder percentage, strategy, total operations, and per-operation counts to `stderr`. |

### Examples
```bash
# Sort with the default adaptive strategy
./push_swap 4 2 5 1 3

# Sort using a specific strategy and print benchmark stats to stderr
./push_swap --complex --bench "42 -5 100 0 7"

# Verify push_swap output with the bonus checker
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker $ARG
```

## Bonus: `checker`
The `checker` binary takes the same integer arguments (without strategy flags), reads stack operations from `stdin` (one per line), executes them, and prints:
- `OK` if stack `a` is sorted in ascending order and stack `b` is empty.
- `KO` otherwise.
- `Error` (to `stderr`) on invalid integers, duplicates, or unknown/malformed operations.

## Error Handling
Both `push_swap` and `checker` print `Error` to `stderr` for:
- Non-integer arguments or integer overflow (`< INT_MIN` or `> INT_MAX`).
- Duplicate integers.
- Empty or whitespace-only arguments.
- Invalid flags (in `push_swap`) or invalid operations (in `checker`).

# Resources
- [Algorithmic complexity](https://viterbi-web.usc.edu/~adamchik/15-121/lectures)
- [Analysis of algorithms](https://en.wikipedia.org/wiki/Analysis_of_algorithms)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)

# AI usage:
AI was definitely used in this project but its usage was limited and strictly restricted to:
- Understanding algorithmic complextiy
- Understanding sorting algorithms
- Help draft this `README.md`
