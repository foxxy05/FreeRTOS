2026-01-22   21:40

Status : #EmbeddedSystems #study 
Tags : [[RTOS Queues]]

# Simple Queue Receive
When a task is ready to receive an item from the *Queue*, by default it received the oldest item. If there is a at least one item in the *Queue*, the receive is processed immediately and the *Task* continues running. It can optionally block the *Task* until the operation can complete. 

What happens when a task calls **Queue Receive**:
1. Kernel checks the queue
2. If data is present:
    - Oldest item is copied out
    - Item is removed from queue
3. If queue is empty:
    - Task **blocks** until data arrives (if timeout > 0)
    - Or returns immediately (if timeout = 0)

Again:
- Kernel controls access
- No race conditions

# References

