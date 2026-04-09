# OS Authentication System for Access Control

A CLI-based multi-user authentication system built in C++ that demonstrates core Operating System concepts through a practical access control implementation.

## Table of Contents

- [Overview](#overview)
- [CO Mapping](#co-mapping)
- [Architecture](#architecture)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Build & Run](#build--run)
- [User Guide](#user-guide)
- [Demo Script](#demo-script)
- [Technical Deep Dive](#technical-deep-dive)
- [Troubleshooting](#troubleshooting)

---

## Overview

This project simulates an OS-level user authentication system with:
- **User registration and login** with hashed password storage
- **Role-based access control** (Admin, User, Guest) — like Unix permissions
- **Priority scheduling** for login requests — like OS process scheduling
- **Mutex synchronization** for concurrent access — like kernel-level locking
- **Memory pool management** for sessions — like OS page frame allocation
- **File-based storage** for credentials and audit logs — like /etc/passwd and /var/log/auth.log

All operations are visible in the CLI through a **Demo Mode** that labels every internal step with its corresponding CO and OS concept.

---

## CO Mapping

| CO | Concept | Where It's Demonstrated |
|----|---------|------------------------|
| CO1 | OS Concepts for Engineering Problems | `auth.cpp` — Role-based access control (ADMIN/USER/GUEST), permission checks, login pipeline orchestration |
| CO2 | Process Scheduling Algorithms | `scheduler.cpp` — Priority queue for login requests. ADMIN=P1 (highest), USER=P3, GUEST=P5. FIFO for same priority |
| CO3 | Synchronization Mechanisms | `sync.cpp` — std::mutex + lock_guard protect shared resources (credential file, audit log, memory pool) during concurrent access |
| CO4 | Memory Allocation Strategies | `memory.cpp` — Pre-allocated fixed-size memory pool with First-Fit allocation for user sessions |
| CO5 | File System & Storage Management | `filemanager.cpp` — File-based credential storage (like /etc/passwd), append-only audit log (like /var/log/auth.log) |

### How COs Work Together (Login Pipeline)

When a user logs in, ALL 5 COs are demonstrated in sequence:

```
User types login credentials
    │
    ▼
[CO2: Scheduling] Login request enqueued into priority queue
    │              Queue sorted by role priority (Admin first)
    ▼
[CO2: Scheduling] Request dequeued (highest priority processed first)
    │
    ▼
[CO3: Synchronization] Mutex acquired for credential file access
    │                   Other threads must WAIT
    ▼
[CO5: File System] Credential file (users.dat) read sequentially
    │               Username and password hash compared
    ▼
[CO1: OS Concepts] Password hash verified, role-based access assigned
    │
    ▼
[CO3: Synchronization] Mutex released — other threads can proceed
    │
    ▼
[CO4: Memory] Session memory block allocated from pool (First-Fit)
    │
    ▼
[CO5: File System] Audit log updated with login event + timestamp
    │
    ▼
✅ Login successful — user has access based on their role
```

---

## Architecture

```
┌─────────────────────────────────────────────────┐
│                   main.cpp                       │
│              (Interactive CLI Menu)               │
├─────────────────────────────────────────────────┤
│                                                   │
│  ┌──────────┐  ┌───────────┐  ┌──────────────┐  │
│  │ auth.cpp │  │ sync.cpp  │  │ scheduler.cpp│  │
│  │  (CO1)   │──│  (CO3)    │──│    (CO2)     │  │
│  │ Auth &   │  │ Mutex &   │  │  Priority    │  │
│  │ RBAC     │  │ Threads   │  │  Queue       │  │
│  └────┬─────┘  └───────────┘  └──────────────┘  │
│       │                                           │
│  ┌────┴─────┐  ┌───────────────┐                 │
│  │memory.cpp│  │filemanager.cpp│                 │
│  │  (CO4)   │  │    (CO5)      │                 │
│  │ Session  │  │ Credential &  │                 │
│  │ Pool     │  │ Audit Log     │                 │
│  └──────────┘  └───────────────┘                 │
│                                                   │
│  ┌──────────────────────────────────────────┐    │
│  │            logger.cpp                     │    │
│  │  (Colored CLI Output + Demo Mode)         │    │
│  └──────────────────────────────────────────┘    │
├─────────────────────────────────────────────────┤
│  config.h — All constants and enums              │
└─────────────────────────────────────────────────┘
```

---

## Project Structure

```
testauth/
├── include/                  # Header files (declarations)
│   ├── config.h              # Global constants, Role enum, helpers
│   ├── logger.h              # Colored CLI output interface
│   ├── filemanager.h         # File I/O interface (CO5)
│   ├── memory.h              # Memory pool interface (CO4)
│   ├── scheduler.h           # Priority queue interface (CO2)
│   ├── sync.h                # Synchronization interface (CO3)
│   └── auth.h                # Authentication interface (CO1)
├── src/                      # Source files (implementations)
│   ├── main.cpp              # Entry point + interactive menu
│   ├── logger.cpp            # ANSI colored output + demo mode
│   ├── filemanager.cpp       # Credential & audit log file ops
│   ├── memory.cpp            # First-Fit session memory pool
│   ├── scheduler.cpp         # Priority-based login scheduler
│   ├── sync.cpp              # Mutex + concurrent login simulation
│   └── auth.cpp              # Auth logic + role-based access
├── data/                     # Runtime data (created automatically)
│   ├── users.dat             # Credential store (like /etc/passwd)
│   └── audit.log             # Audit trail (like /var/log/auth.log)
├── Makefile                  # Build with make
├── CMakeLists.txt            # Build with cmake
└── README.md                 # This file
```

---

## Prerequisites

### On Mac M4 (Primary Target)

Install Xcode Command Line Tools (one-time setup):

```bash
xcode-select --install
```

This installs `clang++`, `make`, and everything needed. No other dependencies.

### Verify Installation

```bash
g++ --version    # Should show Apple clang
make --version   # Should show GNU Make
```

---

## Build & Run

### Option 1: Using Make (Recommended)

```bash
cd testauth

# Build
make

# Run
make run

# Clean (removes binary + data files)
make clean
```

### Option 2: Using CMake

```bash
cd testauth
mkdir build && cd build
cmake ..
make
./authsystem
```

### Option 3: Direct Compilation`

```bash
cd testauth
g++ -std=c++17 -Wall -Wextra -Iinclude -pthread -o authsystem \
    src/main.cpp src/logger.cpp src/filemanager.cpp \
    src/memory.cpp src/scheduler.cpp src/sync.cpp src/auth.cpp
./authsystem
```

---

## User Guide

### Main Menu

When you run the program, you'll see:

```
  ========================================
   OS Authentication System
  ========================================

  Status: Not logged in
  Demo Mode: ON

  [1] Register User          (CO1 + CO5)
  [2] Login                   (CO1-CO5)
  [3] Logout                  (CO4 + CO5)
  [4] Admin Panel             (CO1)
  [5] Simulate Concurrent     (CO2 + CO3)
  [6] View Memory Pool        (CO4)
  [7] View Audit Log          (CO5)
  [8] Toggle Demo Mode
  [0] Exit

  Choose option:
```

### Option Details

#### [1] Register User
- Prompts for: username, password, role (ADMIN/USER/GUEST)
- Hashes the password and stores in `data/users.dat`
- Logs the event in `data/audit.log`
- **Demo mode shows:** File write operations, mutex lock/unlock, hash computation

#### [2] Login
- Prompts for: username, password
- Runs the full pipeline: Schedule → Sync → Verify → Allocate → Log
- Updates the "Logged in as" status in the menu
- **Demo mode shows:** All 5 COs in action — queue state, mutex events, file reads, memory allocation

#### [3] Logout
- Frees the session memory block back to the pool
- Logs the event
- **Demo mode shows:** Memory deallocation, file write

#### [4] Admin Panel
- Only accessible when logged in as ADMIN
- Shows a table of all registered users
- If a non-admin tries to access, it shows "Access Denied" and logs the attempt
- **Demo mode shows:** Permission check, file read of all records

#### [5] Simulate Concurrent Logins
- Spawns 5 threads that try to login simultaneously
- Each thread acquires/releases mutexes, enqueues scheduler requests, allocates memory
- **This is the most impressive demo option** — shows real-time thread contention
- **Demo mode shows:** Thread creation, mutex lock/wait/release, queue state changes, memory allocation per thread

#### [6] View Memory Pool
- Displays a visual table of all memory blocks
- Shows which blocks are ALLOCATED (red) vs FREE (green)
- Shows the owner of each allocated block
- Displays pool statistics (allocated/free count)

#### [7] View Audit Log
- Displays all entries from `data/audit.log`
- Each entry has a timestamp
- Requires USER or ADMIN role (GUEST is denied)

#### [8] Toggle Demo Mode
- **ON (default):** Every internal operation is printed with colored tags and CO labels
- **OFF:** Only results are shown (clean output)
- Toggle during the demo to show the difference

---

## Demo Script

Follow this sequence for your presentation. Each step is designed to showcase specific COs.

### Step 1: Start the Application

```bash
make run
```

The system initializes and shows the menu. Demo mode is ON by default.

**What to explain:** "The system initializes the file system (CO5) by creating data files, sets up the priority scheduler (CO2), and pre-allocates a memory pool (CO4) — just like an OS does at boot time."

### Step 2: Register 3 Users

Register these users in order:

```
Option 1 → Username: admin1    Password: admin123    Role: ADMIN
Option 1 → Username: john      Password: john123     Role: USER
Option 1 → Username: visitor   Password: guest123    Role: GUEST
```

**What to explain:** "Each registration hashes the password (like /etc/shadow), acquires a mutex to safely write to the credential file (CO3), stores the record (CO5), and logs the event. Notice the colored tags showing each step."

### Step 3: Login as Admin

```
Option 2 → Username: admin1    Password: admin123
```

**What to explain:** "Watch the full login pipeline — the request enters the priority queue (CO2), mutex is acquired for credential verification (CO3), the file is read sequentially (CO5), password hash is compared (CO1), session memory is allocated from the pool using First-Fit (CO4), and the audit log is updated (CO5). All 5 COs in one operation."

### Step 4: Access Admin Panel

```
Option 4
```

**What to explain:** "The system checks if the current user has ADMIN role before granting access — this is role-based access control (CO1), similar to how Unix checks if you're root before allowing access to /etc/shadow."

### Step 5: View Memory Pool

```
Option 6
```

**What to explain:** "This shows the session memory pool (CO4). Block 0 is allocated to admin1. The remaining blocks are free. This is First-Fit allocation — the system scanned from block 0 and allocated the first available block, just like how an OS manages page frames."

### Step 6: Logout Admin

```
Option 3
```

**What to explain:** "Logout frees the session memory block (CO4) and logs the event (CO5). The block is now available for reuse."

### Step 7: Simulate Concurrent Logins (THE SHOWSTOPPER)

```
Option 5
```

**What to explain:** "This spawns 5 threads — simulating 5 users trying to login at the same time. Watch how:
- Each thread tries to acquire the mutex (CO3)
- Only ONE thread can enter the critical section at a time
- Other threads WAIT until the mutex is released
- Login requests are enqueued with different priorities (CO2)
- Each successful login allocates a memory block (CO4)
- All events are logged to the audit file (CO5)

Without the mutex, we'd have race conditions — two threads writing to the same file simultaneously would corrupt data."

### Step 8: View Memory Pool Again

```
Option 6
```

**What to explain:** "Now you can see multiple blocks allocated — one for each concurrent login. This is the memory pool after the simulation."

### Step 9: View Audit Log

```
Option 7
```

**What to explain:** "Every operation we performed is recorded here with timestamps — registrations, logins, logouts, the concurrent simulation. This is append-only logging (CO5), just like /var/log/auth.log on a real system."

### Step 10: Toggle Demo Mode

```
Option 8 (turn OFF)
Option 2 → Login as john/john123
```

**What to explain:** "With demo mode OFF, you see clean output — just the result. Toggle it back ON to see the internals. This shows that the OS concepts are always running under the hood, even when not visible."

---

## Technical Deep Dive

### Password Hashing (auth.cpp)

```
Input: "admin123"
  → std::hash<string> → numeric hash → stored as string in users.dat
```

We use C++ standard library's `std::hash`. This is NOT cryptographically secure (a real system would use bcrypt/SHA-256), but it demonstrates the concept of never storing plaintext passwords — which is how `/etc/shadow` works on Unix.

### Priority Scheduling (scheduler.cpp)

```
Priority Queue (min-heap):
  ADMIN → Priority 1 (processed first)
  USER  → Priority 3
  GUEST → Priority 5 (processed last)

Same priority → FIFO order (arrival time)
```

Uses `std::priority_queue` with a custom comparator. This is analogous to the Linux CFS (Completely Fair Scheduler) which uses priority levels to determine which process gets CPU time next.

### Synchronization (sync.cpp)

```
Thread-0 ──→ 🔒 Lock mutex ──→ [Critical Section] ──→ 🔓 Unlock
Thread-1 ──→ ⏳ WAITING...  ──→ 🔒 Lock mutex ──→ [Critical Section] ──→ 🔓 Unlock
Thread-2 ──→ ⏳ WAITING...  ──→ ⏳ WAITING...  ──→ 🔒 Lock mutex ──→ ...
```

Uses `std::mutex` with `std::lock_guard` (RAII pattern). The lock_guard automatically releases the mutex when it goes out of scope — even if an exception occurs. This prevents deadlocks.

### Memory Pool (memory.cpp)

```
Pool: [10 blocks × 128 bytes = 1280 bytes total]

First-Fit Allocation:
  Scan from block[0] → find first FREE block → mark as ALLOCATED

Block[0]: ALLOCATED - admin1  (128B)
Block[1]: FREE      - ---     (128B)
Block[2]: ALLOCATED - john    (128B)
...
```

Pre-allocated at startup (like OS reserving physical memory). First-Fit is the simplest allocation strategy — it's fast but can cause fragmentation. Real OS also uses Best-Fit and Worst-Fit strategies.

### File Storage (filemanager.cpp)

```
users.dat (like /etc/passwd):
  admin1|1234567890|ADMIN
  john|9876543210|USER
  visitor|5555555555|GUEST

audit.log (like /var/log/auth.log):
  [2024-01-15 10:30:00] REGISTER: admin1 (Role: ADMIN)
  [2024-01-15 10:30:15] LOGIN_SUCCESS: admin1 (Role: ADMIN, Session: block[0])
  [2024-01-15 10:31:00] LOGOUT: admin1
```

Credential file uses pipe-delimited format (like Unix /etc/passwd uses colon-delimited). Audit log is append-only — entries are never modified or deleted, maintaining forensic integrity.

---

## Troubleshooting

### "command not found: g++"
Run `xcode-select --install` on Mac. This installs the compiler.

### "No such file or directory: data/users.dat"
The program creates the `data/` directory automatically on first run. If it fails, manually create it:
```bash
mkdir data
```

### Emoji/Unicode not displaying correctly
Make sure your terminal supports UTF-8. On Mac Terminal, this is the default. If using a different terminal, check its encoding settings.

### Colors not showing
ANSI escape codes require a compatible terminal. Mac Terminal, iTerm2, and VS Code terminal all support this. If colors appear as garbled text, your terminal doesn't support ANSI codes.

### Concurrent simulation seems sequential
The threads do run concurrently, but the mutex serializes access to shared resources — which is the whole point. The output may appear sequential because only one thread can print at a time (stdout is also a shared resource).
