/*
 * filemanager.h - File-Based Storage Manager
 * 
 * CO5: File System & Storage Management
 * 
 * Purpose: Simulates OS-level file operations for:
 *   1. Credential storage — like /etc/passwd on Unix systems
 *      Format: username|hashed_password|role (one user per line)
 *   2. Audit logging — like /var/log/auth.log on Unix systems
 *      Records every login, logout, and failed attempt with timestamps
 * 
 * Why files instead of a database:
 *   - OS subjects expect file-level I/O understanding
 *   - Demonstrates sequential vs random file access
 *   - Shows how real OS stores user credentials
 *   - No external dependencies needed
 */

#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include "config.h"

// Represents a single user record stored in users.dat
struct UserRecord {
    std::string username;
    std::string passwordHash;
    Role role;
};

namespace FileManager {
    // Initialize data directory and files if they don't exist
    void initialize();

    // --- Credential File Operations (simulates /etc/passwd) ---

    // Save a new user record to users.dat
    bool saveUser(const UserRecord& user);

    // Load a specific user by username
    bool loadUser(const std::string& username, UserRecord& outUser);

    // Load all users (for admin panel display)
    std::vector<UserRecord> loadAllUsers();

    // Check if a username already exists
    bool userExists(const std::string& username);

    // --- Audit Log Operations (simulates /var/log/auth.log) ---

    // Append an entry to the audit log with timestamp
    void writeAuditLog(const std::string& event);

    // Read and return all audit log entries
    std::vector<std::string> readAuditLog();
}

#endif // FILEMANAGER_H
