# Part 2: Mutex with Priority Inheritance

Implement a mutex with priority inheritance.

- No functions that automatically do priority inheritance (PTHREAD_PRIO_INHERIT)
- When a higher-priority thread waits for a mutex, temporarily raise the owner's priority to match
- When the mutex is unlocked, restore the owner's original priority and give the mutex to the highest-priority waiting thread (this implementation tracks one waiter, assumed to be the highest priority)

## Files

- `main.c` - testcase: three threads at low, medium, and high priority with a blocking situation
- `mutex.c` - priority inheritance mutex module (init, lock, unlock)
- `mutex.h` - mutex.c header file, `pi_mutex_t` and `thread_arg` structs
- `plan.txt` - personal note file

## How it works

Init sets up a `pi_mutex_t` with a pthread mutex and cond for waiting, `locked = 0`, and no waiter.

- **lock** - if free, the caller becomes owner and records its base and effective priority; if held, the caller becomes the waiter and, if its priority is higher than the owner's effective priority, raises the owner to match with `pthread_setschedparam`, then waits on the cond
- **unlock** - restores the owner to its base priority, clears `locked` and the waiter state, then signals the waiting thread so it can take the mutex

Test output:
```
low prio thread req
low prio thread start
med prio thread start
high prio thread req
low prio thread done
high prio thread start
med prio thread end
high prio thread end
```

## Priority Inversion and Inheritance

Priority inversion occurs when tasks with high priorities have to wait for tasks with lower priorities to finish, thus "inverting" the priorities. In this case, the higher priority (HP) task is waiting because it requires a mutex that was taken first by a lower priority (LP) task, and that lower priority task was preempted by a medium priority (MP) task that doesn't use the mutex. Without priority inheritance, the HP has to wait for the MP to finish in order for the LP to release the mutex. This implementation uses priority inheritance where the LP will "inherit" the HP priority level so that it can finish without needing to wait for the MP to finish.