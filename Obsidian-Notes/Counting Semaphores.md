2026-03-07   14:29

Status : #EmbeddedSystems #study 
Tags : [[RTOS Semaphores]]

# Counting Semaphores
*Counting Semaphores* are basically counters which are used to change the tasks. These are used to manage a shared resource that has limitations on the number of simultaneous users. They can be configured to hold a maximum value, called *Ceiling*. 

For example;
	Lets say we have a network resource that can accommodate two simultaneous Socket connections but say there are three tasks that need the access. Based on the priority and the *Semaphore count*, the Socket connections are made between the tasks and the network resource. 
	The first two socket connections are made based on priority, *Semaphores are Taken*. As soon as any of the tasks is finished, *Semaphores are Given*. The *Semaphore* is then *Taken* by the remaining task and it is then executed. The tasks wait for the *Semaphore* for their execution.
	This process is then repeated throughout.

This is all handled by the Kernel.
*Counting Semaphores* must be given back when the resource it represents becomes available again.


> **IMP**
> *Waiting* is where RTOS differs from the other *Semaphore* implementations. The task can *timeout* during the *wait*. If a task fails to acquire a *Semaphore* in time, it must not access the shared resource and must take an alternative course of action
> 	  This alternative can be any number of actions which can vary from a simple log to a shutdown due to a severe failure




 


# References

