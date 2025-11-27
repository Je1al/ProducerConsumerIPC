# ProducerConsumerIPC

A classic implementation of the **Producer-Consumer problem** using **Inter-Process Communication (IPC)** mechanisms in C. This project demonstrates synchronization between multiple processes using POSIX semaphores and a shared memory buffer protected by a `pshared` mutex.

## Overview

This program simulates a scenario where a **single producer** generates integer data items and places them into a fixed-size circular buffer in shared memory. **Two separate consumer processes** read these items concurrently from the buffer:

- **Consumer 1**: Writes data to the console (`stdout`)
- **Consumer 2**: Writes data to an output file (`out.txt`)

**Synchronization is crucial** to prevent race conditions and manage buffer capacity. The project utilizes the following POSIX synchronization primitives:

- **Shared Memory**: Used as the medium for the shared circular buffer
- **POSIX Named Semaphores**: Used to track the number of empty slots (for producer) and full slots (for consumers)
- **Process-Shared Mutex** (`pthread_mutex_t`): Protects critical sections to ensure only one process modifies shared buffer indices or data at any time

## Features

- ✅ **Multi-Process Synchronization**: Uses `fork()` to create producer and consumer processes
- ✅ **Shared Data Implementation**: Via `shm_open()` and `mmap()`
- ✅ **Semaphore Management**: Uses named POSIX semaphores (`sem_open()`) for robust flow control
- ✅ **Critical Section Protection**: Protects shared resources with a process-shared mutex
- ✅ **Circular Buffer**: Efficient FIFO data structure in shared memory

##  Prerequisites

To compile and run this code, you need:

- **POSIX-compliant system** (Linux, macOS, or WSL on Windows)
- **C compiler** (GCC or Clang)
- **POSIX libraries** (`librt`, `libpthread`)
