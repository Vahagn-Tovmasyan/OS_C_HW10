# HW10 – Thread Synchronization

## Problem 1 – Broken Counter

| Mode | Expected counter | Actual counter |
|---|---:|---:|
| No synchronization | 4000000 | 3403953 |
| Mutex | 4000000 | 4000000 |
| Spinlock | 4000000 | 4000000 |

**Short answer:** Without synchronization, multiple threads can read and modify the counter simultaneously, causing a race condition. Since `counter++` is not atomic, updates may be lost. Both mutexes and spinlocks prevent this by allowing only one thread at a time to execute the critical section.

**Screenshot:**

<img width="460" height="171" alt="image" src="https://github.com/user-attachments/assets/3e5a4c65-a011-4d82-880b-2d6b0bda506f" />

## Problem 2 – Bank Account

| Configuration | Final balance | Real time (s) | User time (s) | System time (s) |
|---|---:|---:|---:|---:|
| Mutex + Short | 0 | 0.012 | 0.000 | 0.005 |
| Spinlock + Short | 0 | 0.008 | 0.002 | 0.001 |
| Mutex + Long | 0 | 0.871 | 0.026 | 0.096 |
| Spinlock + Long | 0 | 1.001 | 0.649 | 0.030 |

**Short answer:** For short critical sections, spinlocks can be faster because they avoid the overhead of blocking and waking waiting threads. In this test, the spinlock took 0.008 seconds compared to 0.012 seconds for the mutex. For long critical sections, the mutex was faster and consumed less CPU time. Spinning is worse when the lock is held for a long time because waiting threads continuously consume CPU resources instead of sleeping.

**Screenshot:**

<img width="460" height="394" alt="image" src="https://github.com/user-attachments/assets/75c3d963-6c59-483f-bda6-9547a6eda6d7" />

## Problem 3 – Bounded Buffer

The program produced 10 items and consumed all 10 items.

**Short answer:** Semaphores control the number of empty and full slots but do not provide exclusive access to the shared buffer. Without a mutex, multiple producers or consumers could simultaneously modify the buffer and its position variables. The mutex prevents these race conditions by allowing only one thread at a time to access the critical section.

**Screenshot:**

<img width="329" height="311" alt="image" src="https://github.com/user-attachments/assets/74fba407-a28c-4e44-8e9d-cfa6e2c28350" />

## Problem 4 – Ordered Printing

The observed output follows the required order: `A 0`, `B 0`, `C 0`, `A 1`, `B 1`, `C 1`, and so on.

**Short answer:** Using only `sleep()` is unreliable because thread execution depends on the operating system's scheduler, and sleep durations do not guarantee execution order. Semaphores enforce the required order by allowing each thread to execute only after receiving a signal from the previous thread.

**Screenshot:**

<img width="329" height="226" alt="image" src="https://github.com/user-attachments/assets/37893457-170a-442f-ba6d-a811571fd8eb" />

## Problem 5 – Printer Pool

The expected maximum number of simultaneous print jobs is 3.

**Short answer:** If the semaphore is initialized to 1, only one thread can use a printer at a time, leaving the other printers unused. If it is initialized to a value greater than the number of printers, more threads may enter the printing section than there are available printers, violating the resource limit.

**Screenshot:**

<img width="348" height="282" alt="image" src="https://github.com/user-attachments/assets/f7b20bee-1ca4-4d39-ba6f-0b4fc67965f3" />
