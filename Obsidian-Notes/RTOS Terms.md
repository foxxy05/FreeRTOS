2026-01-12   21:09

Status : #EmbeddedSystems #study 
Tags : [[RTOS]]
# RTOS Terms

1. **PROCESS**
	A process is an independent program instance with its own memory space, resources and protection or isolation from other processes. Basically process is unaffected by the surrounding processes.
	Eg. The processes on the Task Manager, such as Chrome, VS Code etc. All of them are separate processes operating independently of each other. The failure of one, i.e. say the Chrome browser stops responding, it shouldn't affect the other running processes since they have their own memory space and resources.

2. **TASKS**
	A task is the most basic schedulable unit, basically an infinite loop for each task. These tasks are scheduled and run according to the scheduler. All the tasks share the same memory and resources and thus the failure of one might result in the failure of multiple tasks. That is why scheduling is important and that is why scheduling algorithms are important.
	
3. **THREADS**
	A thread is mostly a conceptual cousin of task. A thread is basically a single execution path inside a process that shares the code, data and heap with the process but has its own stack and registers. It can crash the whole process but the other processes are still safe and independent from the same.
	
	Usually there is not concept of multiple processes in RTOS (its mostly a GPOS concept), so the terms *Tasks* and *Threads* are synonymous here. 
	In the context of RTOS, these terms are often used interchangeably.

Some differences between a Task and Thread can be:
	- Task runs insider the firmware and thread runs insider the process
	- Task memory is not isolated but thread memory is isolated to the process


# References

