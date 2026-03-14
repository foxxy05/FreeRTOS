2026-03-07   16:02

Status : #EmbeddedSystems #study 
Tags : [[RTOS IPC (Inter Process Communication)]]

# RTOS Mutexes
*Mutexes*, or *Mutual Exclusions* is what they stand for, are basically a type of Semaphore. They are a type of the *Binary Semaphore* to be specific, with an additional feature of *Priority Inheritance*. *Mutexes* also have a sense of *Ownership*, which means it can only be released by .These are used in case of shared resources, i.e. same *Semaphore Signaling*

The feature of *Priority Inheritance* is what separates *Mutexes* from *Binary Semaphores*. 
Consider this example,
	There are three tasks, TaskA, TaskB and TaskC with a descending order of priority. Say TaskA and TaskC rely on a *Semaphore* to give access to a resource which is shared between them. Say TaskC acquired the *Semaphore* and starts its execution. 
		Now TaskA is waiting on the *Semaphore* and thus is blocked
	But now, since TaskB is a higher priority task, it will *preempt* TaskC and thus execute first. After the execution of TaskB, TaskC finishes its task. After which TaskA will run
		TaskA wont *preempt* TaskB because it is already blocked.

This is called *Priority Inversion*, in which the highest priority task (TaskA), has to wait for the completion of the other lower priority tasks. This loses out on the sense of priority.

This is where *Mutexes* come into play with their *Priority Inheritance feature*. 
	They temporarily change the priority of the tasks to avoid causing major delays in the system. The scheduler temporarily increases the priority of the lower priority task until it release the *Mutex*. After which, the task is pushed down to its previous priority and the Task Execution takes place according to the defined priorities.

Also, *normal Mutex* cause dead blocks when working with *Nested Tasks* which share the same resources. Since the *Mutex* is already taken by the *Master Task*, the *Nested Task* are unable to take the same *Mutex* again since it is preoccupied by the *Master Task*. 
This is solved as follows:
	The *Recursive Mutex* allows claiming the *Mutex* multiple times, which removes the dead blocks for the *Nested Tasks* and thus allows smooth functioning. Although, these *Recursive Mutexes* are then to be further returning the claimed *Ownership* the same number of times it was claimed. It is basically maintained as a count.

# References

