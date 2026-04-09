/*
 * sync.h - Synchronization Manager
 * 
 * CO3: Synchronization Mechanisms in Real-Time Applications
 * 
 * Purpose: Demonstrates how an OS uses synchronization primitives
 *   (mutex, lock_guard) to protect shared resources when multiple
 *   threads (processes) access them concurrently.
 * 
 * Shared resources that need protection:
 *   1. Credential file (users.dat) — multiple threads reading simultaneously
 *   2. Audit log file (audit.log) — multiple threads writing simultaneously
 *   3. Memory pool — multiple threads allocating/freeing blocks
 *   4. Scheduler queue — multiple threads enqueuing requests
 * 
 * Without synchronization:
 *   - Race condition: Two threads read/write the same file simultaneously
 *   - Data corruption: Partial writes to credential file
 *   - Lost updates: Audit log entries overwritten
 * 
 * With synchronization (what we demonstrate):
 *   - Mutex ensures only ONE thread accesses a resource at a time
 *   - lock_guard provides RAII-based automatic unlock (no deadlocks)
 *   - Threads wait their turn, and the CLI shows this visually
 */

#ifndef SYNC_H
#define SYNC_H

#include <mutex>
#include <string>
#include <functional>
#include "config.h"
#include "scheduler.h"
#include "memory.h"

class SyncManager {
public:
    // Get the global mutex for credential file access
    static std::mutex& getAuthMutex();

    // Get the global mutex for audit log access
    static std::mutex& getLogMutex();

    // Simulate concurrent login attempts from multiple threads
    // This is the main demo function for CO3
    // It spawns MAX_CONCURRENT_LOGINS threads, each trying to authenticate
    static void simulateConcurrentLogins(Scheduler& scheduler, MemoryPool& memPool);

private:
    // Worker function executed by each thread
    // Each thread: enqueues a request → acquires mutex → authenticates → releases mutex
    static void loginWorker(
        int threadId,
        const std::string& username,
        Role role,
        Scheduler& scheduler,
        MemoryPool& memPool
    );
};

#endif // SYNC_H
