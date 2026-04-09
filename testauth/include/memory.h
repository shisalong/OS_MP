/*
 * memory.h - Session Memory Pool Manager
 * 
 * CO4: Memory Allocation Strategies
 * 
 * Purpose: Simulates how an OS kernel manages memory for active processes.
 *   Instead of using raw new/delete for each session, we pre-allocate a
 *   fixed-size memory pool and manage blocks manually — just like how
 *   an OS manages physical memory frames.
 * 
 * Concepts demonstrated:
 *   - Fixed-size memory pool (like OS page frames)
 *   - Block allocation/deallocation (like malloc/free)
 *   - Memory fragmentation awareness
 *   - First-fit allocation strategy
 * 
 * Each "block" in the pool represents one active user session.
 * When a user logs in, a block is allocated. On logout, it's freed.
 */

#ifndef MEMORY_H
#define MEMORY_H

#include <string>
#include <vector>
#include "config.h"

// Represents one block in the memory pool
struct MemoryBlock {
    int blockId;
    bool allocated;          // true = in use, false = free
    std::string owner;       // Username of the session owner
    int size;                // Block size in bytes
};

class MemoryPool {
public:
    MemoryPool();

    // Allocate a block for a user session (returns block ID, -1 if pool full)
    int allocate(const std::string& username);

    // Free a block by username (simulates session logout)
    bool deallocate(const std::string& username);

    // Display the current state of the memory pool (visual table)
    void displayPool() const;

    // Get pool usage statistics
    int getAllocatedCount() const;
    int getFreeCount() const;

    // Check if a user has an active session
    bool hasSession(const std::string& username) const;

private:
    // The memory pool — fixed array of blocks, pre-allocated at startup
    std::vector<MemoryBlock> pool;
};

#endif // MEMORY_H
