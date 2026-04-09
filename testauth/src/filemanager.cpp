/*
 * filemanager.cpp - Implementation of File-Based Storage
 * 
 * CO5: File System & Storage Management
 * 
 * How credential storage works:
 *   - users.dat stores one user per line in format: username|passwordHash|ROLE
 *   - This mirrors how Unix /etc/passwd stores user info in delimited format
 *   - Sequential read is used for lookup (simulates linear file scan)
 * 
 * How audit logging works:
 *   - audit.log uses append-only writes (like a real system log)
 *   - Each entry has a timestamp, mimicking syslog format
 *   - File is never overwritten, only appended to — this is how
 *     real OS audit logs work for forensic integrity
 * 
 * File access pattern:
 *   - Credentials: Read-heavy (checked on every login)
 *   - Audit log: Write-heavy (appended on every event)
 */

#include "filemanager.h"
#include "logger.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <filesystem>

// CO5: Initialize the data directory and create empty files if needed
// This simulates an OS creating its filesystem structure on first boot
void FileManager::initialize() {
    // Create data directory if it doesn't exist
    std::filesystem::create_directories("data");

    // Create users.dat if it doesn't exist (like initializing /etc/passwd)
    std::ifstream checkUsers(USERS_FILE);
    if (!checkUsers.good()) {
        std::ofstream createFile(USERS_FILE);
        createFile.close();
        Logger::demo(LogModule::FILEMGR, "Created credential store: " + USERS_FILE, "CO5: File System");
    }
    checkUsers.close();

    // Create audit.log if it doesn't exist (like initializing /var/log/auth.log)
    std::ifstream checkLog(AUDIT_LOG_FILE);
    if (!checkLog.good()) {
        std::ofstream createFile(AUDIT_LOG_FILE);
        createFile.close();
        Logger::demo(LogModule::FILEMGR, "Created audit log: " + AUDIT_LOG_FILE, "CO5: File System");
    }
    checkLog.close();
}

// CO5: Save a user record to the credential file
// Uses append mode — new users are added to the end of the file,
// similar to how useradd appends to /etc/passwd
bool FileManager::saveUser(const UserRecord& user) {
    std::ofstream file(USERS_FILE, std::ios::app);
    if (!file.is_open()) {
        Logger::error("Failed to open " + USERS_FILE + " for writing");
        return false;
    }

    // Write in delimited format: username|hash|role
    file << user.username << "|" << user.passwordHash << "|" << roleToString(user.role) << "\n";
    file.close();

    Logger::demo(LogModule::FILEMGR,
        "Wrote user record: " + user.username + " → " + USERS_FILE,
        "CO5: File Write");
    return true;
}

// CO5: Load a specific user by scanning the credential file line by line
// This is a sequential search — O(n) — simulating how the OS reads
// /etc/passwd linearly to find a matching username
bool FileManager::loadUser(const std::string& username, UserRecord& outUser) {
    std::ifstream file(USERS_FILE);
    if (!file.is_open()) return false;

    Logger::demo(LogModule::FILEMGR,
        "Reading credential store: " + USERS_FILE,
        "CO5: File Read");

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string uname, hash, role;

        // Parse the pipe-delimited format
        std::getline(stream, uname, '|');
        std::getline(stream, hash, '|');
        std::getline(stream, role, '|');

        if (uname == username) {
            outUser.username = uname;
            outUser.passwordHash = hash;
            outUser.role = stringToRole(role);
            file.close();

            Logger::demo(LogModule::FILEMGR,
                "Found user record: " + username + " (sequential scan)",
                "CO5: File Search");
            return true;
        }
    }

    file.close();
    return false;
}

// CO5: Load all user records — used by admin panel to list users
std::vector<UserRecord> FileManager::loadAllUsers() {
    std::vector<UserRecord> users;
    std::ifstream file(USERS_FILE);
    if (!file.is_open()) return users;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream stream(line);
        std::string uname, hash, role;
        std::getline(stream, uname, '|');
        std::getline(stream, hash, '|');
        std::getline(stream, role, '|');

        users.push_back({uname, hash, stringToRole(role)});
    }

    file.close();
    Logger::demo(LogModule::FILEMGR,
        "Loaded " + std::to_string(users.size()) + " user records from " + USERS_FILE,
        "CO5: File Read");
    return users;
}

// CO5: Check if username exists in credential file
bool FileManager::userExists(const std::string& username) {
    UserRecord temp;
    return loadUser(username, temp);
}

// CO5: Append an event to the audit log with timestamp
// Uses append-only mode — the log is never modified, only extended.
// This mirrors how real OS audit logs maintain integrity.
void FileManager::writeAuditLog(const std::string& event) {
    std::ofstream file(AUDIT_LOG_FILE, std::ios::app);
    if (!file.is_open()) {
        Logger::error("Failed to write audit log");
        return;
    }

    // Generate timestamp (like syslog format)
    std::time_t now = std::time(nullptr);
    char timestamp[64];
    std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now));

    file << "[" << timestamp << "] " << event << "\n";
    file.close();

    Logger::demo(LogModule::FILEMGR,
        "Audit log updated: " + event,
        "CO5: Append-Only Log");
}

// CO5: Read all audit log entries for display
std::vector<std::string> FileManager::readAuditLog() {
    std::vector<std::string> entries;
    std::ifstream file(AUDIT_LOG_FILE);
    if (!file.is_open()) return entries;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) entries.push_back(line);
    }

    file.close();
    Logger::demo(LogModule::FILEMGR,
        "Read " + std::to_string(entries.size()) + " audit log entries",
        "CO5: File Read");
    return entries;
}
