*This project has been created as part of the 42 curriculum by msars.*

# &#x1F9D1;&#x200D;&#x1F4BB; Codexion

## Description

"Codexion" is a variation of the "Dining Philosophers Problem".

Here, we have a number of coders in a circle with as many USB dongles between each pair of coders. They alternatively compile, debug, or refactor. To compile, they need two dongles, and they can take the ones left an right from them. If a dongle is used by one coder, it cannot be used by their neighbor. The dongles need to cool down after being used.

The coders pitifully burn out of boredom if they haven't been compiling for too long. The simulation ends when all coders have done a certain number of compilations, or when a poor coder burns out.

The goal of this project is to learn about proper multithreading and mutexes. In short: there is a thread for each coder plus a monitoring thread. Data races are prevented by

## Instructions

Build the program with `make`. The usual `make` rules are implemented.

Run it with
```
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```
The first 7 arguments must be integers &ge; 0. Times are in milliseconds. `scheduler` can be `fifo` or `edf`.

This will print a series of log messages to the standard output, describing state changes the coders.

The program should run without any threading errors. This can be checked with Helgrind:
```
valgrind --tool=helgrind ./codexion <arguments>
```
or DRD:
```
valgrind --tool=drd ./codexion <arguments>
```

## Thread Synchronization Mechanisms

### Threads

As said, there's a thread for each coder, plus a monitoring thread. The latter checks if the simulation is finished, i.e. one of the coders if burned out of if all the coders have reached their target. Furthermore, it checks de dongle's cooldown times and updates their cooldown state.

### Mutexes

For each coder and for each dongle there's a mutex for reading and writing their state.

There is also a mutex for the log messages, and one for reading and changing the `is_finished` flag.

The mutexes are always locked before reading or writing and unlocked after, to prevent data races.

For example: the coder's state is put in it's own lil' struct: `is_working`, `burnout_deadline` and `n_compiles`. This is written by the coder thread and read by the monitor thread in `check_if_finished()`. Rather than reading each field separately which could catch the struct mid-update, the whole struct is copied in one locked operation in `check_if_finished()`. It then evaluates the data after unlocking, so the mutex is held only long enough to get a consistent snapshot, and the monitor never blocks other threads while it does the burnout-deadline comparison.

### Conditions

There is a pthread condition for each dongle. This will get a broadcast if the dongle's state is changed: on enqueue, on release and on the end of a cooldown period. A broadcast is done to all of the dongles' conditions if the monitoring thread signals the simulation is over.

## Blocking Cases Handled

### Deadlock Prevention

The Coffmann conditions are necessary conditions for system for a deadlock to happen. If we can break at least one of them, our system can't deadlock.

* *Mutual Exclusion:* The dongles can be used by only one coder at a time. So this one holds.
* *Hold and Wait:* The coders wait for both dongles to be free; only then they take them. This one is broken.
* *No Preemption:* Coders can't take dongles away from each other. This one holds.
* *Circular wait:* The order of enqueueing for the left and right dongles depends on the coder's index' parity (even or odd). Hence, a situation where coders waiting for each other in a circle doesn't occur. So this condition is broken.

### Starvation Prevention

Burnout is prevented by FIFO and EDF scheduling, given feasible time parameters. (Because the coders have all the same compile, debug, refactor and burnout times and the dongles have all the same cooldown times, FIFO and EDF will result in the same behavior.)

### Cooldown Handling

The dongles' cooldown times are monitored in the monitoring thread. Their `cooling_down` flag is then set to `0` if they're cooled down and a condition is broadcast. This is then read by the function `dongle_available()`, which is read in the neighboring coders' threads.

### Burnout Detection

The monitoring thread also monitors if one of the coders if burned out and if all the coders have reached their target.

If this is detected, the flag `is_finished` in `struct s_cdxn` is set to `1` and the thread is finished. The flag is read in the coder threads and the loops in there are stopped. Furthermore, a condition is broadcast to all the dongles, which is received in the waiting loops (where the coders wait for the dongles), so there's no unnecessary waiting at the end of the simulation.

The monitoring thread sleeps 1 ms each cycle. With this, we reach a precision below 10 ms.

### Log Serialization

As said, there's a mutex for logs. This prevents interleaving of log messages.

## Resources

* <https://www.geeksforgeeks.org/c/multithreading-in-c/>
* <https://en.wikipedia.org/wiki/Dining_philosophers_problem>
* <https://www.geeksforgeeks.org/computer-networks/conditions-for-deadlock-in-distributed-system/>
* <https://valgrind.org/docs/manual/hg-manual.html>

LLMs (Claude and a bit of Gemini) were used to bounce ideas, to help with pthread concepts and syntax, setting up the Makefile and debugging.
