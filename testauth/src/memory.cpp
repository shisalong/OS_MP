/*
 * memory.cpp - Implementation of Session Memory Pool
 * 
 * CO4: Memory Allocation Strategies
 * 
 * Allocation Strategy: First-Fit
 *   - Scans the pool from the beginning
 *   - Allocates the FIRST free block found
 *   - This is the simplest and most common strategy used in OS memory management
 *   - Trade-off: Fast allocation, but can cause external fragmentation
 * 
 * Why a memory pool instead of dynamic allocation:
 *   - Predictable memory usage (no heap fragmentation)
 *   - O(1) deallocation (just mark block as free)
 *   - Simulates how OS manages fixed-size page frames
 *   - Pool is pre-allocated at startup, like OS reserving physical memory
 * 
 * Visual display shows the pool state as a table:
 *   [Block 0: ALLOCATED - john (128B)]
 *   [Block 1: FREE      -      (128B)]
 *   [Block 2: ALLOCATED - jane (128B)]
 */

#include "memory.h"
#include "logger.h"
#include <iostream>
#include <iomanip>

// ANSI colors for pool display
const std::string MEM_RED   = "\033[31m";
const std::string MEM_GREEN = "\033[32m";
const std::string MEM_RESET = "\033[0m";
const std::string MEM_BOLD  = "\033[1m";

// CO4: Constructor — pre-allocate the entire memory pool
// This is like the OS setting up its page frame table at boot time.
// All blocks start as FREE and available for allocation.
MemoryPool::MemoryPool() {
    pool.resize(MAX_SESSIONS);
    for (int i = 0; i < MAX_SESSIONS; i++) {
        pool[i] = {i, false, "", SESSION_BLOCK_SIZE};
    }
    Logger::demo(LogModule::MEMORY,
        "Memory pool initialized: " + std::to_string(MAX_SESSIONS) +
        " blocks x " + std::to_string(SESSION_BLOCK_SIZE) + "B = " +
        std::to_string(MAX_SESSIONS * SESSION_BLOCK_SIZE) + "B total",
        "CO4: Pool Init");
}

// CO4: First-Fit Allocation
// Scans from block 0 upward, allocates the first free block found.
// Returns the block ID on success, -1 if the pool is full.
int MemoryPool::allocate(const std::string& username) {
    Logger::demo(LogModule::MEMORY,
        "Searching for free block (First-Fit strategy)...",
        "CO4: Allocation");

    for (int i = 0; i < (int)pool.size(); i++) {
        if (!pool[i].allocated) {
            // Found a free block — allocate it
            pool[i].allocated = true;
            pool[i].owner = username;

            Logger::demo(LogModule::MEMORY,
                "Allocated block[" + std::to_string(i) + "]: " +
                std::to_string(SESSION_BLOCK_SIZE) + "B → " + username,
                "CO4: First-Fit");
            return i;
        }
    }

    // Pool is full — no free blocks available
    Logger::demo(LogModule::MEMORY,
        "Pool FULL — no free blocks available!",
        "CO4: Out of Memory");
    return -1;
}

// CO4: Deallocation — free a block by marking it as available
// This is O(1) lookup by owner, then just flips the allocated flag.
// The block's memory isn't actually erased (like real OS behavior —
// freed memory still contains old data until overwritten).
bool MemoryPool::deallocate(const std::string& username) {
    for (auto& block : pool) {
        if (block.allocated && block.owner == username) {
            block.allocated = false;
            block.owner = "";

            Logger::demo(LogModule::MEMORY,
                "Freed block[" + std::to_string(block.blockId) + "]: " +
                std::to_string(SESSION_BLOCK_SIZE) + "B released by " + username,
                "CO4: Deallocation");
            return true;
        }
    }
    return false;
}

// CO4: Visual display of the memory pool state
// Shows each block's status in a formatted table — useful for demo
void MemoryPool::displayPool() const {
    Logger::header("Session Memory Pool (CO4: Memory Allocation)");
    std::cout << std::endl;

    std::cout << "  Strategy: First-Fit | Block Size: "
              << SESSION_BLOCK_SIZE << "B | Total Blocks: "
              << MAX_SESSIONS << std::endl;
    std::cout << "  Total Pool Size: "
              << MAX_SESSIONS * SESSION_BLOCK_SIZE << " bytes" << std::endl;
    std::cout << std::endl;

    // Table header
    std::cout << "  " << MEM_BOLD
              << std::left << std::setw(10) << "Block"
              << std::setw(14) << "Status"
              << std::setw(16) << "Owner"
              << std::setw(10) << "Size"
              << MEM_RESET << std::endl;
    std::cout << "  " << std::string(50, '-') << std::endl;

    // Each block row
    for (const auto& block : pool) {
        std::cout << "  "
                  << std::left << std::setw(10) << ("[" + std::to_string(block.blockId) + "]");

        if (block.allocated) {
            std::cout << MEM_RED << std::setw(14) << "ALLOCATED" << MEM_RESET
                      << std::setw(16) << block.owner
                      << std::setw(10) << (std::to_string(block.size) + "B");
        } else {
            std::cout << MEM_GREEN << std::setw(14) << "FREE" << MEM_RESET
                      << std::setw(16) << "---"
                      << std::setw(10) << (std::to_string(block.size) + "B");
        }
        std::cout << std::endl;
    }

    // Summary
    std::cout << std::endl;
    std::cout << "  Allocated: " << getAllocatedCount() << "/" << MAX_SESSIONS
              << " | Free: " << getFreeCount() << "/" << MAX_SESSIONS << std::endl;
}

int MemoryPool::getAllocatedCount() const {
    int count = 0;
    for (const auto& block : pool) {
        if (block.allocated) count++;
    }
    return count;
}

int MemoryPool::getFreeCount() const {
    return MAX_SESSIONS - getAllocatedCount();
}

bool MemoryPool::hasSession(const std::string& username) const {
    for (const auto& block : pool) {
        if (block.allocated && block.owner == username) return true;
    }
    return false;
}
