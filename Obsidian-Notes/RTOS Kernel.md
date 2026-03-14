2026-01-21   17:49

Status : #EmbeddedSystems #study 
Tags : [[RTOS]]

# RTOS Kernel
A Kernel is nothing but a set of functions and data structures *inside the firmware*, whose job is to control the CPU execution. It is just a part of the whole Firmware which is responsible for controlling the CPU.

The Kernel basically owns the CPU after the schedular start. What happens is :
- Kernel sets up timer interrupts
- Kernel initializes task lists
- Kernel picks the first task
- Kernel starts running it
  
After the Scheduler starts, the main function is done controlling the execution.
**The Kernel basically runs the scheduler and thus the controls the OS operations.**
The scheduler, run by the Kernel, runs on a basic rule :
	**"Run the highest priority tasks first"**

**When switching tasks, the Kernel :**
- Saved CPU registers of the current task
- Saved the Stack pointer
- Loads the registers of the new tasks
- Restores stack pointer
- Continues execution

**The Kernel controls the time:**
If we introduce task delay, one might think the task just goes to sleep.
What actually happens is that :
- The Kernel marks the task as blocked
- The Kernel records the wake up time
- The Kernel gives the CPU to another task
- The Kernel wakes the task later

**The Kernel does not:**
- Interfere with the application logic
- Fix the logic bugs magically

**It only**
- Enforces execution rules
- Manages CPU and time

In RTOS, we basically give up the Control of the System to ensure predictability and timing guarantees. The Kernel enforces rules even if the tasks misbehave. 
	**"Its a transfer of authority"**

# References

