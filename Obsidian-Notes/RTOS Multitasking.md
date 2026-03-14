2026-01-21   12:53

Status : #EmbeddedSystems #study 
Tags : [[RTOS]]

# RTOS Multitasking
Multitasking basically means the ability of an OS/RTOS to :
- Manage multiple tasks
- Decide *which* tasks run
- Decide *when* to which
- Decide *who* waits

	On a *Single Core MCU*, only one instruction set runs at a time. Basically speaking, running multiple tasks parallelly is physically impossible! So, multitasking is achieved by *Context Switching*

###### CONTEXT SWITCHING
When RTOS switches tasks:
- It must save the CPU registers of the current tasks
- It must save the Stack Pointer
- It must load the registers of the new task
- It must restore its stack pointer

The tasks are always some state or another:
1. **Running                :**   Currently being executed on the CPU
2. **Blocked                 :**   Can run, but CPU is busy
3. **Ready                     :**   Waiting for something
4. **Suspended       :**   Explicitly stopped, ignored by the kernel

RTOS, a big part of it, is about moving tasks between these states. This is all based on rules, which are handled by the Scheduler. There are two ways to do it :
- **Cooperative Multitasking** 
	In this method, the task must voluntarily give up the ownership of the CPU. The OS does not forcibly stop the ongoing task. It does this by explicitly calling a block function 
	( delay, waiting for an event or waiting for an input ) or by explicitly calling a yield function.
	Well,
	What goes wrong with this way is that if some task has bug, the first task never yields and the next task is never run! The OS can't intervene and thus is helpless!
	Bare-metal works similar to *Cooperative Multitasking*, and are not reliable for real-time

- **Preemptive Multitasking**
	In this method, the rule changes, a task can be forcibly stopped by the Kernel. 
	Tasks don't get the choice to give up the CPU ownership anymore, it is done when:
	1.  A higher priority task becomes ready, the Kernel immediately switches to it
	2. The Time slice expires, if enabled, the Kernel switches the tasks of same priority after a predefined fixed intervals
	3. An Interrupt triggers a Semaphore or queue, the Kernel reevaluates scheduling






# References

