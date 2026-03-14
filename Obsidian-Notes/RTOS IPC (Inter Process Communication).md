2026-01-21   20:43

Status : #EmbeddedSystems #study 
Tags : [[RTOS]]

# RTOS IPC (Inter Process Communication)
Inter Process Communication is a general OS Term, but in the context of RTOS it is simply means Inter Tasks Communication since there are not multiple processes. IPC generally means safe communication and coordination between Tasks and ISRs.
Basically,
	"Inter-Process Communication (IPC) in an RTOS is a set of kernel-provided mechanisms that allow tasks and interrupts to safely exchange data and synchronize execution in a preemptive, shared-memory system"


**IPC exists to solve four core problems:**
- Data Integrity
- Synchronization
- Resource Ownership
- Deterministic Blocking
  
Various such IPCs exist, with each having a different responsibility and functionality
1. [[RTOS Queues]]
2. [[RTOS Semaphores]]
3. [[RTOS Mutexes]]



# References

