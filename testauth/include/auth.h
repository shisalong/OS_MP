/*
 * auth.h - Authentication & Access Control Manager
 * 
 * CO1: Use Relevant OS Concepts for Solving Engineering Problems
 * 
 * Purpose: Implements the core authentication system that ties all
 *   OS concepts together. This module handles:
 *   1. User registration — creates credentials, stores in file (CO5)
 *   2. User login — schedules request (CO2), acquires mutex (CO3),
 *      verifies credentials (CO5), allocates session (CO4)
 *   3. User logout — frees session memory (CO4), logs event (CO5)
 *   4. Role-based access control — Admin/User/Guest permissions (CO1)
 * 
 * Password hashing:
 *   Uses a simple hash function (not cryptographic — this is an OS
 *   project, not a security project). In a real system, you'd use
 *   bcrypt or SHA-256. Our hash is just for demonstration.
 * 
 * Access Control Model:
 *   - ADMIN: Can register users, view all users, view logs, manage sessions
 *   - USER:  Can login, view own session, view logs
 *   - GUEST: Can login, view own session only
 *   This mirrors Unix permission levels (root / user / other)
 */

#ifndef AUTH_H
#define AUTH_H

#include <string>
#include "config.h"
#include "scheduler.h"
#include "memory.h"

namespace Auth {
    // Register a new user (stores credentials in file)
    bool registerUser(const std::string& username, const std::string& password, Role role);

    // Authenticate a user (full pipeline: schedule → sync → verify → allocate)
    bool login(const std::string& username, const std::string& password,
               Scheduler& scheduler, MemoryPool& memPool);

    // Logout a user (free session memory, log event)
    bool logout(const std::string& username, MemoryPool& memPool);

    // Simple hash function for password storage
    std::string hashPassword(const std::string& password);

    // Admin panel — display all registered users
    void showAllUsers();

    // Check if current user has permission for an action
    bool hasPermission(Role userRole, const std::string& action);
}

#endif // AUTH_H
