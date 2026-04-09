/*
 * sync.cpp - Implementation of Synchronization Manager
 * 
 * CO3: Synchronization Mechanisms in Real-Time Applications
 * 
 * How the concurrent login simulation works:
 * 
 *   1. We spawn N threads (simulating N users trying to login at once)
 *   2. Each thread tries to:
 *      a. Enqueue a login request into the scheduler (needs mutex)
 *      b. Access the credential file to verify password (needs mutex)
 *      c. Allocate a session in the memory pool (needs mutex)
 *      d. Write to the audit log (needs mutex)
 * 
 *   3. The mutex ensures only ONE thread does each operation at a time
 *   4. Other threads WAIT (block) until the mutex is released
 *   5. The CLI shows lock/wait/release events in real-time
 * 
 * Key C++ synchronization primitives used:
 *   - std::mutex: The lock itself
 *   - std::lock_guard<std::mutex>: RAII wrapper that auto-unlocks
 *     when it goes out of scope (prevents deadlocks from exceptions)
 *   - std::thread: OS-level thread creation
 * 
 * Why lock_guard instead of manual lock/unlock:
 *   - If an exception occurs between lock() and unlock(), the mutex
 *     stays locked forever (deadlock). lock_guard prevents this by
 *     automatically unlocking in its destructor.
 */

#include "sync.h"
#include "logger.h"
#include "filemanager.h"
#include <thread>
#include <vector>
#include <chrono>
#include <iostream>

// CO3: Global mutexes for shared resource protection
// These are static — one instance shared across all threads
static std::mutex authMutex;  // Protects credential file access
static std::mutex logMutex;   // Protects audit log writes

std::mutex& SyncManager::getAuthMutex() { return authMutex; }
std::mutex& SyncManager::getLogMutex()  { return logMutex; }

// CO3: Worker function — executed by each thread
// Demonstrates the full lifecycle of a synchronized login attempt
void SyncManager::loginWorker(
    int threadId,
    const std::string& username,
    Role role,
    Scheduler& scheduler,
    MemoryPool& memPool
) {
    std::string tid = "Thread-" + std::to_string(threadId);

    Logger::demo(LogModule::SYNC,
        "🧵 " + tid + " started for user: " + username,
        "CO3: Thread Creation");

    // Small random delay to simulate real-world timing differences
    std::this_thread::sleep_for(std::chrono::milliseconds(100 * threadId));

    // --- Step 1: Enqueue login request (needs scheduler mutex) ---
    {
        // CO3: lock_guard acquires the mutex here
        // If another thread holds it, THIS thread blocks (waits)
        Logger::demo(LogModule::SYNC,
            "🔒 " + tid + " acquiring AUTH mutex...",
            "CO3: Mutex Lock");

        std::lock_guard<std::mutex> lock(authMutex);

        Logger::demo(LogModule::SYNC,
            "✅ " + tid + " LOCKED auth mutex",
            "CO3: Critical Section Enter");

        // Critical section — only one thread executes this at a time
        scheduler.enqueue(username, role);

        // Simulate authentication work
        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        // Allocate session memory
        memPool.allocate(username);

        Logger::demo(LogModule::SYNC,
            "🔓 " + tid + " releasing AUTH mutex",
            "CO3: Mutex Unlock");

        // lock_guard destructor runs here → mutex automatically released
    }

    // --- Step 2: Write audit log (needs log mutex) ---
    {
        Logger::demo(LogModule::SYNC,
            "🔒 " + tid + " acquiring LOG mutex...",
            "CO3: Mutex Lock");

        std::lock_guard<std::mutex> lock(logMutex);

        Logger::demo(LogModule::SYNC,
            "✅ " + tid + " LOCKED log mutex",
            "CO3: Critical Section Enter");

        FileManager::writeAuditLog("CONCURRENT_LOGIN: " + username + " (" + tid + ")");

        Logger::demo(LogModule::SYNC,
            "🔓 " + tid + " releasing LOG mutex",
            "CO3: Mutex Unlock");
    }

    Logger::demo(LogModule::SYNC,
        "🧵 " + tid + " completed",
        "CO3: Thread Exit");
}

// CO3: Main simulation — spawns multiple threads to demonstrate synchronization
void SyncManager::simulateConcurrentLogins(Scheduler& scheduler, MemoryPool& memPool) {
    Logger::header("Concurrent Login Simulation (CO3: Synchronization)");

    // Test users for the simulation
    struct TestUser {
        std::string name;
        Role role;
    };

    std::vector<TestUser> testUsers = {
        {"admin_sim",  Role::ADMIN},
        {"user1_sim",  Role::USER},
        {"user2_sim",  Role::USER},
        {"guest1_sim", Role::GUEST},
        {"guest2_sim", Role::GUEST}
    };

    // Limit to MAX_CONCURRENT_LOGINS
    int count = std::min((int)testUsers.size(), MAX_CONCURRENT_LOGINS);

    Logger::info("Spawning " + std::to_string(count) + " concurrent login threads...");
    Logger::info("Watch how mutex controls access to shared resources:\n");

    // CO3: Create and launch threads
    // Each thread runs loginWorker independently
    std::vector<std::thread> threads;
    for (int i = 0; i < count; i++) {
        threads.emplace_back(
            loginWorker, i, testUsers[i].name, testUsers[i].role,
            std::ref(scheduler), std::ref(memPool)
        );
    }

    // CO3: Wait for all threads to complete
    // join() blocks the main thread until each worker finishes
    for (auto& t : threads) {
        t.join();
    }

    Logger::success("All " + std::to_string(count) + " concurrent logins processed!");
    Logger::info("No race conditions — mutex ensured safe access.\n");
}
