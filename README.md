# Minitalk

**Inter-Process Communication Using UNIX Signals**

Minitalk is a 42 School project that focuses on implementing a simple inter-process communication (IPC) system using UNIX signals.

The project consists of two independent processes: a **Client** and a **Server**. They communicate by exchanging `SIGUSR1` and `SIGUSR2` signals, allowing the client to transmit a string to the server without using traditional communication mechanisms such as sockets or pipes.

Each character is transmitted bit by bit, using an 8-bit representation. The server receives the signals, reconstructs the original bytes, and displays the resulting message.

The project explores UNIX signal handling, process management, bitwise operations, data transmission, and synchronization between processes.

---

## Features

- Client-server communication using UNIX signals.
- Bit-by-bit data transmission.
- 8-bit character representation.
- `SIGUSR1` represents binary `1`.
- `SIGUSR2` represents binary `0`.
- Most Significant Bit (MSB) first transmission.
- Signal-based acknowledgment mechanism.
- Message reconstruction on the server.
- Dynamic memory allocation for received messages.
- Separate Mandatory and Bonus implementations.

## Communication Protocol

Minitalk uses two UNIX signals to represent binary data:

| Signal | Binary Value |
|---|---|
| `SIGUSR1` | `1` |
| `SIGUSR2` | `0` |

Each character is converted into 8 bits and transmitted sequentially, starting from the Most Significant Bit (MSB) and ending with the Least Significant Bit (LSB).

### Transmission Example

The character `A` has the following ASCII representation:

```text
Character: A
Binary:    01000001
```

The client transmits the bits using the following sequence:

```text
SIGUSR2 -> 0
SIGUSR1 -> 1
SIGUSR2 -> 0
SIGUSR2 -> 0
SIGUSR2 -> 0
SIGUSR2 -> 0
SIGUSR2 -> 0
SIGUSR1 -> 1
```

The server receives the signals and reconstructs the original character using bitwise operations.

## Acknowledgment Mechanism

The implementation uses an acknowledgment (ACK) mechanism to synchronize communication between the client and server.

This prevents the client from continuously sending signals without allowing the server enough time to process them.

### Communication Flow

1. The client sends one bit using `SIGUSR1` or `SIGUSR2`.
2. The server receives and processes the signal.
3. The server sends `SIGUSR2` back to acknowledge the received bit.
4. The client waits until the acknowledgment is received.
5. The process repeats until the entire message has been transmitted.

### Message Completion

Every transmitted message ends with a null terminator (`\0`).

When the server receives the null terminator:

1. It considers the message complete.
2. It displays the reconstructed message.
3. It releases the allocated message buffer.
4. It sends `SIGUSR1` to notify the client that transmission has finished.

## Project Structure

```text
minitalk/
│
├── client.c
├── server.c
├── minitalk.h
│
├── client_bonus.c
├── server_bonus.c
├── minitalk_bonus.h
│
├── libft/
│
└── Makefile
```

| File | Description |
|---|---|
| `client.c` | Mandatory client implementation |
| `server.c` | Mandatory server implementation |
| `minitalk.h` | Shared definitions for the mandatory implementation |
| `client_bonus.c` | Bonus client implementation |
| `server_bonus.c` | Bonus server implementation |
| `minitalk_bonus.h` | Shared definitions for the Bonus implementation |
| `libft/` | Utility library used by the project |
| `Makefile` | Compilation and build instructions |

## Implementations

### Mandatory

The Mandatory implementation provides the core communication functionality.

**Client**

- Accepts the server PID and message as command-line arguments.
- Validates the provided arguments.
- Converts each character into an 8-bit representation.
- Sends each bit using UNIX signals.
- Waits for an acknowledgment before transmitting the next bit.

**Server**

- Starts and displays its process ID (PID).
- Waits for incoming UNIX signals.
- Reconstructs characters from received bits.
- Accumulates the received data into a dynamically allocated buffer.
- Displays the complete message when the null terminator is received.
- Releases the message buffer after processing.

### Bonus

The Bonus implementation provides a separate version of the client and server.

It follows the same signal-based communication protocol and acknowledgment mechanism.

The standard Minitalk Bonus objectives include:

- **Message Acknowledgment:** The server acknowledges the reception of a complete message.
- **Unicode Support:** The communication system supports Unicode characters, including accented characters, Arabic text, and emojis.

**Implementation Note:** The current code includes acknowledgment after individual bits and a final completion notification. Unicode compatibility should be verified through testing with non-ASCII input before claiming full Bonus compliance.

### Mandatory vs Bonus

| Feature | Mandatory | Bonus Objective |
|---|:---:|:---:|
| Client-server communication | ✓ | ✓ |
| UNIX signal communication | ✓ | ✓ |
| Bitwise data transmission | ✓ | ✓ |
| Message reconstruction | ✓ | ✓ |
| Message acknowledgment | — | ✓ |
| Unicode support | — | ✓ |

## Compilation

Clone the repository:

```bash
git clone <repository-url>
cd minitalk
```

### Mandatory Compilation

Build the mandatory client and server:

```bash
make
```

This generates:

```text
client
server
```

### Bonus Compilation

Build the Bonus client and server:

```bash
make bonus
```

This generates:

```text
client_bonus
server_bonus
```

### Makefile Commands

| Command | Description |
|---|---|
| `make` | Compile the mandatory implementation |
| `make bonus` | Compile the Bonus implementation |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and executables |
| `make re` | Clean and rebuild the mandatory implementation |

## Usage

### 1. Start the Server

Run the server:

```bash
./server
```

The server displays its PID:

```text
Server PID: 12345
```

### 2. Start the Client

Open another terminal and execute:

```bash
./client 12345 "Hello from Minitalk!"
```

Replace `12345` with the actual PID displayed by the server.

The server receives and displays:

```text
Hello from Minitalk!
```

### Bonus Usage

Start the Bonus server:

```bash
./server_bonus
```

Then execute the Bonus client:

```bash
./client_bonus 12345 "Hello from Bonus!"
```

Use the PID displayed by the Bonus server.

## Technologies & Concepts

- **C Programming Language**
- UNIX Signals (`SIGUSR1`, `SIGUSR2`)
- Process Identification (`PID`)
- Signal Handling (`sigaction`)
- Process Communication (IPC)
- Bitwise Operations and Bit Manipulation
- Binary Data Representation
- Static Variables
- Dynamic Memory Allocation
- Signal Synchronization
- Makefile and Compilation

## Learning Objectives

Through this project, I developed a deeper understanding of:

- Inter-process communication using UNIX signals.
- Sending signals between processes using `kill()`.
- Handling asynchronous signals using `sigaction()`.
- Converting characters into binary representations.
- Using bitwise shifting and bitwise operators.
- Synchronizing communication between independent processes.
- Managing persistent state using static variables.
- Dynamically allocating and releasing memory.
- Reconstructing data from individual bits.

---

