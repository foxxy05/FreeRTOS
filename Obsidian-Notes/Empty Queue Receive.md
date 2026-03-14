2026-01-23   12:06

Status : #EmbeddedSystems #study 
Tags : [[RTOS Queues]]

# Empty Queue Receive
An empty queue receive occurs when a task attempts to receive data from a queue that contains no items, causing the task to either block, fail immediately, or timeout depending on the specified wait time.

In an *Empty Queue Receive*, there is no cached data, no last data and just nothing to read. 
Empty Queues do not magically remember the last data. Based on the *Specified Timeout*, three behaviors are possible

- **Wait Time = 0**
	*Non-Blocking Receive*
		It basically only checks once and if an empty *Queue* is found, it returns *failure* immediately. The task continues running without any blocking
	It is typically used for *Optional Data* or for *Polling-style logic*

- **Wait Time > 0**
	*Time-Blocking Receive*
		In this case, the task waits for the data till a certain *Specified Timeout*, until then it is sent to sleep. In case the data arrives in time, the Kernel copies it out and the task becomes ready before this takes place

- **Wait Time = portMAX_DELAY**
	*Forever Wait*
		In this case, we block the task indefinitely. We suggest to not continue till this data is *Queued*. So the task is blocked indefinitely till the the space becomes available in the *Queue*. You need to consider the fact if the Receiver Task starves or dies, the Sender Task is blocked forever. This is crucial while designing the logic for the system
	This is for the cases where the Receiver Data is very crucial or so as to block the Sender Data on purpose


# References

