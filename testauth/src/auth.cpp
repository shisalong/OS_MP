/*
 * auth.cpp - Implementation of Authentication & Access Control
 * 
 * CO1: Use Relevant OS Concepts for Solving Engineering Problems
 * 
 * This is the central module that orchestrates all OS concepts:
 * 
 * Login Pipeline (demonstrates all 5 COs):
 *   1. [CO2] Login request is enqueued into the priority scheduler
 *   2. [CO2] Scheduler processes the request based on priority
 *   3. [CO3] Mutex is acquired to protect credential file access
 *   4. [CO5] Credential file is read to verify username/password
 *   5. [CO3] Mutex is released after verification
 *   6. [CO4] Session memory block is allocated from the pool
 *   7. [CO5] Audit log is updated with the login event
 *   8. [CO1] Role-based access level is assigned
 * 
 * Password Hashing:
 *   We use a simple DJB2 hash (not cryptographic).
 *   Real OS would use /etc/shadow with SHA-512 + salt.
 *   This is sufficient for demonstrating the concept.
 */

#include "auth.h"
#include "filemanager.h"
#include "logger.h"
#include "sync.h"
#include <iostream>
#include <iomanip>
#include <functional>

// Simple DJB2 hash — converts password string to a numeric hash string
// NOT cryptographically secure — used only for OS concept demonstration
// Real systems use bcrypt, SHA-256, or Argon2
std::string Auth::hashPassword(const std::string& password) {
    std::hash<std::string> hasher;
    size_t hash = hasher(password);
    return std::to_string(hash);
}

// CO1 + CO5: Register a new user
// Creates a user record and stores it in the credential file
bool Auth::registerUser(const std::string& username, const std::string& password, Role role) {
    Logger::demo(LogModule::AUTH,
        "Registration request: " + username + " (Role: " + roleToString(role) + ")",
        "CO1: Access Control");

    // Check if user already exists (CO5: file read)
    if (FileManager::userExists(username)) {
        Logger::error("Username '" + username + "' already exists");
        return false;
    }

    // Hash the password before storing (never store plaintext)
    std::string hash = hashPassword(password);
    Logger::demo(LogModule::AUTH,
        "Password hashed: " + password.substr(0, 2) + "*** → " + hash,
        "CO1: Credential Security");

    // CO3: Acquire mutex before writing to shared credential file
    {
        Logger::demo(LogModule::SYNC,
            "🔒 Acquiring mutex for credential file write...",
            "CO3: Sync");

        std::lock_guard<std::mutex> lock(SyncManager::getAuthMutex());

        Logger::demo(LogModule::SYNC,
            "✅ Mutex acquired — writing credentials",
            "CO3: Critical Section");

        // CO5: Write to credential file
        UserRecord record = {username, hash, role};
        if (!FileManager::saveUser(record)) {
            Logger::error("Failed to save user record");
            return false;
        }

        Logger::demo(LogModule::SYNC,
            "🔓 Mutex released",
            "CO3: Sync");
    }

    // CO5: Log the registration event
    FileManager::writeAuditLog("REGISTER: " + username + " (Role: " + roleToString(role) + ")");

    Logger::success("User '" + username + "' registered successfully (Role: " + roleToString(role) + ")");
    return true;
}

// CO1 + CO2 + CO3 + CO4 + CO5: Full login pipeline
// This single function demonstrates ALL five COs working together
bool Auth::login(const std::string& username, const std::string& password,
                 Scheduler& scheduler, MemoryPool& memPool) {

    Logger::demo(LogModule::AUTH,
        "Login request received: " + username,
        "CO1: Authentication");

    // --- CO2: Schedule the login request ---
    UserRecord user;

    // First, look up the user to determine their role/priority
    if (!FileManager::loadUser(username, user)) {
        Logger::error("User '" + username + "' not found");
        FileManager::writeAuditLog("LOGIN_FAILED: " + username + " (user not found)");
        return false;
    }

    // Enqueue into priority scheduler (CO2)
    scheduler.enqueue(username, user.role);

    // Process from scheduler (CO2: dequeue highest priority)
    LoginRequest request = scheduler.dequeue();

    // --- CO3: Acquire mutex for credential verification ---
    {
        Logger::demo(LogModule::SYNC,
            "🔒 Acquiring mutex for credential verification...",
            "CO3: Sync");

        std::lock_guard<std::mutex> lock(SyncManager::getAuthMutex());

        Logger::demo(LogModule::SYNC,
            "✅ Mutex acquired — verifying credentials",
            "CO3: Critical Section");

        // CO5 + CO1: Verify password hash
        std::string inputHash = hashPassword(password);
        if (inputHash != user.passwordHash) {
            Logger::error("Invalid password for '" + username + "'");
            FileManager::writeAuditLog("LOGIN_FAILED: " + username + " (wrong password)");
            return false;
        }

        Logger::demo(LogModule::AUTH,
            "Password hash matched ✓",
            "CO1: Credential Verification");

        Logger::demo(LogModule::SYNC,
            "🔓 Mutex released",
            "CO3: Sync");
    }

    // --- CO4: Allocate session memory ---
    if (memPool.hasSession(username)) {
        Logger::error("User '" + username + "' already has an active session");
        return false;
    }

    int blockId = memPool.allocate(username);
    if (blockId == -1) {
        Logger::error("No memory available for new session");
        FileManager::writeAuditLog("LOGIN_FAILED: " + username + " (out of memory)");
        return false;
    }

    // --- CO5: Log successful login ---
    FileManager::writeAuditLog("LOGIN_SUCCESS: " + username +
        " (Role: " + roleToString(user.role) +
        ", Session: block[" + std::to_string(blockId) + "])");

    Logger::success("Login successful! Welcome, " + username +
        " (Role: " + roleToString(user.role) + ")");
    return true;
}

// CO4 + CO5: Logout — free session memory and log event
bool Auth::logout(const std::string& username, MemoryPool& memPool) {
    Logger::demo(LogModule::AUTH,
        "Logout request: " + username,
        "CO1: Session End");

    if (!memPool.hasSession(username)) {
        Logger::error("No active session for '" + username + "'");
        return false;
    }

    // CO4: Free the session memory block
    memPool.deallocate(username);

    // CO5: Log the logout event
    FileManager::writeAuditLog("LOGOUT: " + username);

    Logger::success("User '" + username + "' logged out successfully");
    return true;
}

// CO1: Display all registered users (admin-only action)
void Auth::showAllUsers() {
    auto users = FileManager::loadAllUsers();

    if (users.empty()) {
        Logger::info("No registered users found.");
        return;
    }

    Logger::header("Registered Users (CO1: Access Control)");
    std::cout << std::endl;

    const std::string BOLD  = "\033[1m";
    const std::string RESET = "\033[0m";

    // Table header
    std::cout << "  " << BOLD
              << std::left << std::setw(20) << "Username"
              << std::setw(15) << "Role"
              << std::setw(20) << "Password Hash"
              << RESET << std::endl;
    std::cout << "  " << std::string(55, '-') << std::endl;

    for (const auto& user : users) {
        std::cout << "  "
                  << std::left << std::setw(20) << user.username
                  << std::setw(15) << roleToString(user.role)
                  << std::setw(20) << user.passwordHash.substr(0, 16) + "..."
                  << std::endl;
    }
    std::cout << std::endl;
}

// CO1: Role-based permission check
// Simulates Unix-style access control (rwx permissions)
bool Auth::hasPermission(Role userRole, const std::string& action) {
    Logger::demo(LogModule::AUTH,
        "Permission check: " + roleToString(userRole) + " → " + action,
        "CO1: Access Control");

    if (action == "view_users" || action == "manage_sessions") {
        // Admin only
        bool allowed = (userRole == Role::ADMIN);
        Logger::demo(LogModule::AUTH,
            allowed ? "✅ Permission GRANTED" : "❌ Permission DENIED",
            "CO1: RBAC");
        return allowed;
    }

    if (action == "view_logs") {
        // Admin and User
        bool allowed = (userRole == Role::ADMIN || userRole == Role::USER);
        Logger::demo(LogModule::AUTH,
            allowed ? "✅ Permission GRANTED" : "❌ Permission DENIED",
            "CO1: RBAC");
        return allowed;
    }

    if (action == "view_session") {
        // Everyone
        Logger::demo(LogModule::AUTH, "✅ Permission GRANTED", "CO1: RBAC");
        return true;
    }

    return false;
}
