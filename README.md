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
- Simple: sort stack `a` using an **$\mathcal{O}(n)$** algorithm.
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
### Selection sort: $\mathcal{O}(n^2)$
### Chunk-based sort: $\mathcal{O}(n \sqrt n)$
### Radix sort: $\mathcal{O}(n \log n)$
# Instructions
As always, this project has a makefile. \
To use this program take the following commands into account:
- `make` or `make all`: compiles and assembles the `push_swap` program.
- `make bonus`: compiles and assembles the `checker` program.
- `make clean`: removes all object files generated after the compilation process.
- `make fclean`: runs `clean` and removes the binary files.
- `make re`: runs `fclean` then `all`\
To execute the `push_swap` program:\
```./push_swap <set of integers> <flags>```\
*NOTE: The order of the arguments does not matter as long as there are no invalid arguments.*

# Ressources
- [Algorithmic complexity](https://viterbi-web.usc.edu/~adamchik/15-121/lectures/Algorithmic%20Complexity/complexity.html)


