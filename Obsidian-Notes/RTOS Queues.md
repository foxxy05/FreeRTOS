2026-01-22   10:02

Status : #EmbeddedSystems #study 
Tags : [[RTOS IPC (Inter Process Communication)]]

# RTOS Queues
An RTOS Queue is a kernel-managed FIFO (First In First Out) data structure used to safely pass data between tasks or between an interrupt and a task. Queues provide with atomic data transfer, automatic blocking and deterministic behavior. 
Some tasks performed by the Queue are :
1. [[Simple Queue Send]]
2. [[Simple Queue Receive]]
3. [[Full Queue Send]]
4. [[Empty Queue Receive]]

Some critical point of the *RTOS Queues* is :
- **Blocking**
	It means the task is put to a blocking state. It uses no CPU power. Kernel wakes it when the necessary condition is met
- **FIFO Behavior**
	Since the *Queue* is essentially FIFO, this behavior is maintained in RTOS.
- **Common Mistakes**
	- Using queues for shared variables (wrong use-case)
	- Using zero timeout everywhere (accidental polling)
	- Sending large structs frequently (overhead)
	- Forgetting queues copy data (stack variable confusion)



>  **IMP**
> Queue send copies data in, queue receive copies data out, and the kernel handles everything in between.

# References

