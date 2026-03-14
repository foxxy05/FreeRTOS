2026-03-07   15:05

Status : #EmbeddedSystems #study 
Tags : [[RTOS Semaphores]]

# Binary Semaphores
A *Binary Semaphore* is a synchronization primitive whose value can only be *0 or 1*, used primarily to signal events between tasks or between an interrupt and a task.

*Binary Semaphores* can be given more than once, and there is no need for that piece of code to be returned. They can be given by both a function and another Task. 
Two ways this is used is :

1. **Signaling**
	Usually when an ISR takes place, it *Gives* a *Semaphore* which is *Taken* by the task to continue with its execution
2. **Synchronization**
	When two tasks need to be synchronized, the task takes up the *Semaphore*, blocking until the *Semaphore* becomes available or the specified timeout has elapsed

Usually this is used int the sense of a *Producer Task* and a *Consumer Task*. The *Consumer Task* usually never gives the *Semaphore*, otherwise the feedback or signaling from *TaskA* will be missed out on

# References

