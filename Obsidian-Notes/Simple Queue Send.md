2026-01-22   21:37

Status : #EmbeddedSystems #study 
Tags : [[RTOS Queues]]

# Simple Queue Send
When an item is added to the *Queue*, if the space is available, it is added immediately. Since the space is available in the *Queue*, the current task keeps running unless a 
*high-priority* task is waiting on an item to appear in the *Queue*.
This interaction usually takes place within the tasks, but the *Queue* can also be accessed from within an ISR, but this behavior has different rules

What happens when a task calls **Queue Send:
1. The task gives:
    - A pointer to data
    - The size was fixed when the queue was created
2. The **kernel copies** that data into the queue buffer
3. One of three things happens:
    - Queue has space → send succeeds immediately
    - Queue is full → task **blocks** (if timeout > 0)
    - Queue is full → send fails (if timeout = 0)

Important:
- The **data is copied**
- The sender does **not** share memory with the receiver

# References

