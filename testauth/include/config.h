/*
 * config.h - Global Configuration Constants
 * 
 * Purpose: Centralizes all configurable parameters for the authentication system.
 *          Eliminates magic numbers throughout the codebase.
 * 
 * CO Mapping: Supports all COs by providing tunable parameters for
 *             scheduling, memory, file paths, and system limits.
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <string>

// ============================================================
// File Paths (CO5: File System Management)
// These simulate OS-level files like /etc/passwd and /var/log/auth.log
// ============================================================
const std::string USERS_FILE = "data/users.dat";
const std::string AUDIT_LOG_FILE = "data/audit.log";

// ============================================================
// Memory Pool Configuration (CO4: Memory Allocation)
// Simulates a fixed-size memory pool for session management,
// similar to how an OS kernel manages process memory blocks.
// ============================================================
const int MAX_SESSIONS = 10;           // Max concurrent sessions
const int SESSION_BLOCK_SIZE = 128;    // Bytes per session block

// ============================================================
// Scheduler Configuration (CO2: Process Scheduling)
// Defines priority levels for role-based login scheduling,
// similar to how OS assigns priorities to processes.
// ============================================================
const int PRIORITY_ADMIN = 1;          // Highest priority (lower number = higher)
const int PRIORITY_USER = 3;
const int PRIORITY_GUEST = 5;
const int SCHEDULER_TIME_QUANTUM = 2;  // Round Robin time quantum (seconds)

// ============================================================
// Concurrent Login Simulation (CO3: Synchronization)
// Controls the number of threads spawned during the
// concurrent login demo to showcase mutex/synchronization.
// ============================================================
const int MAX_CONCURRENT_LOGINS = 5;

// ============================================================
// User Roles (CO1: OS Concepts - Access Control)
// Maps to OS permission levels: root, user, guest
// ============================================================
enum class Role {
    ADMIN,   // Full access (like root)
    USER,    // Standard access
    GUEST    // Read-only access
};

// Helper: Convert Role enum to readable string
inline std::string roleToString(Role role) {
    switch (role) {
        case Role::ADMIN: return "ADMIN";
        case Role::USER:  return "USER";
        case Role::GUEST: return "GUEST";
        default:          return "UNKNOWN";
    }
}

// Helper: Convert string to Role enum
inline Role stringToRole(const std::string& str) {
    if (str == "ADMIN") return Role::ADMIN;
    if (str == "USER")  return Role::USER;
    return Role::GUEST;
}

// Helper: Get priority based on role (CO2: Scheduling)
inline int roleToPriority(Role role) {
    switch (role) {
        case Role::ADMIN: return PRIORITY_ADMIN;
        case Role::USER:  return PRIORITY_USER;
        case Role::GUEST: return PRIORITY_GUEST;
        default:          return PRIORITY_GUEST;
    }
}

#endif // CONFIG_H
