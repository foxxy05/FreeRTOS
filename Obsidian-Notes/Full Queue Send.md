2026-01-22   22:22

Status : #EmbeddedSystems #study 
Tags : [[RTOS Queues]]

# Full Queue Send
When the *Queue* is full, no information is thrown away. The *Task* attempting to send a data will wait until a space in the *Queue* becomes available, but only up to the *Specified Timeout*. The various cases for the timeout decide the final outcome of the system

- **Block Time = 0**
	*Non-Blocking Send*
		Since there is no *Specified Timeout*, the *Kernel* basically checks once but doesn't wait till the *Queue* space is available. Once the Kernel notices the *Queue* is full, it immediately returns *failure*. The task keeps running, but the *failure* must be addressed and handled properly
	This is used in case the data can be dropped.

- **Block Time > 0**
	*Timed Blocking Send*
		In this case, there is a small *Specified Timeout*. The Task is moved to a blocked state if the *Queue* is full. The Task waits till a space is available in the *Queue* or the *Specified Timeout* expires. In case the space becomes available, the transfer of data takes place or else the it returns *failure*. Then the task keeps running, given the *failure* is addressed and handled appropriately
	This is used in cases where we can some wait some time to collect the data

- **Block Time = portMAX_DELAY**
	*Forever Wait*
		In this case, we block the task indefinitely. We suggest to not continue till this data is *Queued*. So the task is blocked indefinitely till the the space becomes available in the *Queue*. You need to consider the fact if the Receiver Task starves or dies, the Sender Task is blocked forever. This is crucial while designing the logic for the system
	This is for the cases where the Receiver Data is very crucial or so as to block the Sender Data on purpose


# References

