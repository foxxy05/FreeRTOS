2026-03-07   12:39

Status : #EmbeddedSystems #study 
Tags : [[RTOS IPC (Inter Process Communication)]]

# RTOS Semaphores
Semaphores, derived from *Semaphore* has Greek Origin with the approximate English translation being - *Sign-Bearer*. Semaphores are used to indicate that something has happened, they signal events instead of passing Data.

>A semaphore is a kernel-managed synchronization primitive used to signal events or control access to resources between tasks or between an interrupt and a task.

*Semaphores* function like a Ticket Counter, the have a fixed value which can be incremented or decremented based on the *Give* and *Take* logic which allow task allocation by the Kernel. *Semaphores* are basically like counters and help decide a task will be executed or will be waited out. *Semaphores* are basically counters which help track and synchronize task executions per se. These are managed by the Kernel

There are two types if *Semaphores*:
1. [[Counting Semaphores]]
2. [[Binary Semaphores]]

# References

