*This project has been created as part of the 42 curriculum by msars.*

# &#x1F9D1;&#x200D;&#x1F4BB; Codexion

## Description

Codexion is a variation of the "Dining Philosophers Problem".

Here, we have $n$ coders in a circle with $n$ USB dongle between each pair of coders. Thy alternatively compile, debug, or refactor. To compile, they need two dongles; they can take the ones left an right from them. If a is used by one coder, it cannot be used by their neighbor. The dongles need to cool down after being used.

The coders burn out of boredom if they haven't been compiling for too long. The simulation ends when all coders reached a certain number of compilations, or when one of them burns out.

The goal of this project is to learn about proper multithreading and mutexes. In short: there is a thread for each coder and the dongles' states are protected by mutexes.

## Instructions

Build the program with `make`. The usual `make` rules are implemented.

Run it with
```
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```
The first 7 arguments must be integers &ge; 0, `number_of_coders` must be &ge; 2. Times are in milliseconds. `scheduler` can be `fifo` or `edf`.

This will print a series of log messages to the standard output, describing state changes the coders.

### Example

```
$ ./codexion 2 1000 100 100 100 2 100 fifo
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
100 1 is debugging
100 2 has taken a dongle
200 1 is refactoring
200 2 has taken a dongle
200 2 is compiling
301 2 is debugging
301 1 has taken a dongle
401 2 is refactoring
401 1 has taken a dongle
401 1 is compiling
501 1 is debugging
501 2 has taken a dongle
601 1 is refactoring
601 2 has taken a dongle
601 2 is compiling
701 2 is debugging
701 1 has taken a dongle
```

### &le; 1 Coders

`number_of_coders` &le; 1 is excluded, because for one coder, we don't have two dongles, and the case with no coders at all is trivial.

## Blocking Cases Handled

## Thread Synchronization Mechanisms

## Resources

* <https://www.geeksforgeeks.org/c/multithreading-in-c/>
* <https://en.wikipedia.org/wiki/Dining_philosophers_problem>

LLMs (Claude and a bit of Gemini) were used to bounce ideas, to help with pthread concepts and syntax, setting up the Makefile and debugging.
