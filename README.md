*This project has been created as part of the 42 curriculum by msars.*

# &#x1F9D1;&#x200D;&#x1F4BB; Codexion

## Description

"Codexion" is a variation of the ["Dining Philosophers Problem"](#ref_wikip_philo).

Here, we have a number of coders in a circle, with one USB dongle placed between each adjacent pair of coders. They alternately compile, debug, or refactor. To compile, they need two dongles, and they can take the ones left and right from them. If a dongle is used by one coder, it cannot be used by their neighbor. The dongles need to cool down after being used.

The coders pitifully burn out of boredom if they haven't been compiling for too long. The simulation ends when all coders have done a certain number of compilations, or when a poor coder burns out.

The goal of this project is to learn about proper [multithreading](#ref_gfg_multithr) and mutexes. In short: there is a thread for each coder plus a monitoring thread. Data races are prevented by locking and unlocking mutexes for reading and writing data.

## Instructions

### Build

Build the program with `make`.

The usual `make` rules are implemented: `codexion` / `all` (default), `clean`, `fclean` and `re`. There is also a rule `tsan`; see below.

### Run

Run it with
```
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compilations_required> <dongle_cooldown_time> <scheduler>
```
The arguments (except for `scheduler`) must be integers &ge; 0 (&le; 9 digits). Times are in milliseconds. `scheduler` can be `fifo` (first in first out) or `edf` (earliest deadline first).

This will print a series of log messages to the standard output, describing state changes of the coders.

For example:
```
./codexion 4 2000 100 100 100 3 100 edf
```

### Check for Data Races

The program should run without any threading errors. This can be checked with [ThreadSanitizer](#ref_tsan) and the Valgrind tools [DRD](#ref_drd) and [Helgrind](#ref_hg) (although there's an issue with the latter one).

#### ThreadSanitizer

For ThreadSanitizer, there is a `make` rule `tsan`: first build with
```
make fclean tsan
```
and run Codexion as usual. On some machines Codexion has to be run with
```
setarch -R ./codexion <arguments>
```
The flag `-R`, or `--addr-no-randomize`, [disables randomization of the virtual address space](#ref_setarch).

Don't forget `fclean` when you want to build the program without ThreadSanitizer again.

#### DRD

For DRD, run
```
valgrind --tool=drd ./codexion <arguments>
```

#### Helgrind

[It is known](#ref_hg_bug) that Helgrind can flag false positives for certain glibc versions when the function `pthread_cond_timedwait()` is used, which it is in this project.

If you still want to use it, you can run
```
valgrind --tool=helgrind --suppressions=codexion_hg.supp ./codexion <arguments>
```
The false positives are then suppressed; the file `codexion_hg.supp` contains the corresponding function stack. (This might only work for certain combinations of versions of Valgrind and glibc)

For an unsuppressed check, leave out the `--suppressions` flag.

## Thread Synchronization Mechanisms

### Threads

As said, there's a thread for each coder, plus a monitoring thread.

A coder thread goes through a cycle of waiting for the dongles, taking them, compiling, releasing the dongles, debugging, refactoring and enqueueing for the dongles again.

The monitoring thread checks if the simulation is finished, i.e. if one of the coders is burned out or if all the coders have reached their target. Furthermore, it checks the dongle's cooldown times and updates their cooldown state.

In the coder thread, `pthread_cond_timedwait()` is used for the coding, debugging and refactoring states. With this, one waits either for the coder to be finished, or for a broadcast, which is sent when the simulation is done.

`pthread_cond_timedwait()` is used rather than `usleep()`, because otherwise the program keeps waiting for the coders to finish what they're doing.

Since `pthread_condattr_setclock()` is not allowed according to the subject text, the default clock is used: `CLOCK_REALTIME`. (It's unlikely that it happens, but it's good to know that this clock can jump if the system clock is adjusted by an NTP synchronization or a  manual change.)

### Mutexes

For each coder and for each dongle, there's a mutex for reading and writing their state.

There is also a mutex for the log messages, and one for reading and changing the `is_finished` flag.

The mutexes are always locked before reading or writing and unlocked after, to prevent data races.

For example: the coder's state is put in its own lil' struct: `burnout_deadline` and `n_compilations`. This is written by the coder thread and read by the monitor thread in `check_if_finished()`. Rather than reading each field separately, which could catch the struct mid-update, the struct is copied in one locked operation. The data is then evaluated after unlocking, so the mutex is held only long enough to get a consistent snapshot. The monitor thread never blocks other threads while it does the burnout-deadline comparison.

### Conditions

There is a pthread condition `wakeup_cond` for each dongle and each coder. A dongle's `wakeup_cond` will get a broadcast when the dongle's state is changed: on enqueue and on release. A broadcast is done to all `wakeup_cond` if the monitoring thread signals the simulation is over.

## Blocking Cases Handled

### Deadlock Prevention

The [Coffman conditions](#ref_gfg_coffm) are necessary conditions for a deadlock to occur in a system. If we can break at least one of them, our system can't deadlock.

*Mutual Exclusion:* The dongles can be used by only one coder at a time. So this one holds.

*Hold and Wait:* The coders wait for both dongles to be free; only then do they take them. This one is broken.

*No Preemption:* Coders can't take dongles away from each other. This one holds.

*Circular wait:* The order of enqueueing for the left and right dongles depends on the coder's index' parity (even or odd). Each `t_coder` struct has two pointers to dongle structs (`s_dongle *`): `dongle1` and `dongle2`. During the initialization of the coders and the dongles, for even-numbered coders (starting from 0) `dongle1` is assigned to the dongle on their left and `dongle2` to the dongle on their right; for odd-numbered coders it's the other way around. Hence, a situation where coders would wait for each other in a circle doesn't occur. So this condition is broken.

Furthermore, for the case of EDF scheduling, a tie-breaker condition is implemented in case the burnout deadlines are equal: the coder with odd index is queued first. (Even index in the code, actually, because there we count from 0.) This breaks circularity, so this Coffman condition is broken here too.

### Starvation Prevention

FIFO and EDF scheduling give the best burnout prevention, given the time parameters are feasible.

To make sure coders aren't waiting for each other unnecessarily in the beginning, the dongles' queues are initialized with the coders with even indices (odd indices in the code) first. Thus as many coders as possible can start coding right away.

The coders take their dongles under a double mutex lock for both dongles. That means that if a coder has only taken one dongle, their neighbor cannot sneakily take the other dongle first. This prevents unnecessary waiting during the run.

### Cooldown Handling

The dongle's cooldown period is implemented by using the function `pthread_cond_timedwait()`. One waits either for a broadcast, which is sent when the dongle's state is changed (en- or dequeueing) or when the simulation is done, or for the dongle's cooldown period to have passed.

### Burnout Detection

The monitoring thread monitors if one of the coders is burned out and if all the coders have reached their target.

If this is detected, the flag `is_finished` in `struct s_cdxn` is set to `1` and the thread is finished. The flag is read in the coder threads and the loops in there are stopped. Furthermore, a condition is broadcast to all the dongles, which is received in the waiting loops (where the coders wait for the dongles), so there's no unnecessary waiting at the end of the simulation.

The monitoring thread sleeps 1 ms each cycle. With this, we reach a precision below 10 ms.

### Log Serialization

As said, there's a mutex for logs. This prevents interleaving of log messages.

## Resources

* <a id="ref_wikip_philo"></a><https://en.wikipedia.org/wiki/Dining_philosophers_problem>
* <a id="ref_gfg_multithr"></a><https://www.geeksforgeeks.org/c/multithreading-in-c/>
* <a id="ref_gfg_coffm"></a><https://www.geeksforgeeks.org/computer-networks/conditions-for-deadlock-in-distributed-system/>
* <a id="ref_tsan"></a><https://clang.llvm.org/docs/ThreadSanitizer.html>
* <a id="ref_drd"></a><https://valgrind.org/docs/manual/drd-manual.html>
* <a id="ref_hg"></a><https://valgrind.org/docs/manual/hg-manual.html>
* <a id="ref_setarch"></a>`man setarch`
* <a id="ref_hg_bug"></a><https://bugs.kde.org/show_bug.cgi?id=392331>

LLMs (Claude and a bit of Gemini) were used to bounce ideas, help with pthread concepts and syntax, set up the Makefile, and debug.
