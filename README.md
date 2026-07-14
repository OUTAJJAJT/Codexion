# Codexion

*This project has been created as part of the 42 curriculum by hiouzddo*

## Description

Codexion is a concurrent simulation of coders competing for limited USB dongles in a shared workspace. The program orchestrates multiple threads representing coders who must acquire two dongles to compile quantum code, then debug and refactor. The simulation implements fair resource scheduling (FIFO or EDF) and detects burnout when coders exceed their time-to-burnout threshold.

## Instructions

### Compilation
```bash
make
```

### Execution
```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

### Arguments
- `number_of_coders`: Number of coders (1-N)
- `time_to_burnout`: Milliseconds before burnout (must be >= 0)
- `time_to_compile`: Milliseconds to compile (must be >= 0)
- `time_to_debug`: Milliseconds to debug (must be >= 0)
- `time_to_refactor`: Milliseconds to refactor (must be >= 0)
- `number_of_compiles_required`: Compiles needed to complete (must be >= 0)
- `dongle_cooldown`: Milliseconds before dongle reuse (must be >= 0)
- `scheduler`: Either "fifo" or "edf"

### Example
```bash
./codexion 4 500 100 100 100 2 10 fifo
```
### Run with Data Rease test
```
cc -Wall -Wextra -Werror -pthread -fsanitize=thread -g -o codexion_tsan *.c
./codexion_tsan 4 500 100 100 100 2 10 fifo

```

## Blocking Cases Handled

- **Deadlock Prevention**: Lock ordering (always lock lower index first) prevents circular wait conditions
- **Starvation Prevention**: Priority queue (min-heap) ensures fair scheduling with FIFO and EDF policies
- **Cooldown Handling**: Dongles track `next_available_time_ms` to enforce cooldown periods
- **Precise Burnout Detection**: Monitor thread checks elapsed time since last compile start and triggers burnout within 10ms tolerance
- **Log Serialization**: Print mutex protects all output to prevent interleaved messages
- **Race Condition Prevention**: Stop flag protected by mutex prevents race between monitor and coder threads

## Thread Synchronization Mechanisms

### Mutexes
- `stop_mutex`: Protects simulation stop flag and coder state
- `print_mutex`: Serializes all printf output
- `dongle[i].mutex`: Protects each dongle's state (holder, queue, cooldown)

### Synchronization Strategy
1. **Dongle Acquisition**: Coders register in priority queue, wait for both dongles to be available and holder to be free
2. **Burnout Monitoring**: Separate monitor thread checks `elapsed = now - last_compile_start` for each coder
3. **Work Cycle**: Compile → Debug → Refactor → Release → Reset timer
4. **Timer Reset**: `last_compile_start_ms` is set when acquiring dongles (compile start) and reset after each cycle completes

### Race Condition Prevention
- All shared state (stop flag, compile_count, last_compile_start_ms) accessed under stop_mutex
- Dongle state changes atomic within dongle mutex lock
- Print operations serialized with print_mutex

## Resources

- POSIX Threads: https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/pthread.h.html
- Mutex and Condition Variables: https://man7.org/linux/man-pages/man3/pthread_mutex_init.3p.html
- Scheduling Algorithms: https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling
- Priority Queues: https://en.wikipedia.org/wiki/Binary_heap

## AI Usage

AI was used to:
- Clarify the specification and burnout timing semantics
- Debug timing issues in the monitor thread
- Optimize the priority queue implementation
- Validate thread synchronization patterns
