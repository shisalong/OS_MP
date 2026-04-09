/*
 * main.cpp - Entry Point & Interactive CLI Menu
 * 
 * Purpose: Provides a menu-driven interface for the authentication system.
 *   This is the single entry point for the entire demo. All OS concepts
 *   (CO1-CO5) are accessible through the menu options.
 * 
 * Menu Options:
 *   [1] Register User      → CO1 (Access Control) + CO5 (File I/O)
 *   [2] Login               → CO1 + CO2 + CO3 + CO4 + CO5 (Full Pipeline)
 *   [3] Logout              → CO4 (Memory Free) + CO5 (Audit Log)
 *   [4] Admin Panel         → CO1 (Role-Based Access Control)
 *   [5] Concurrent Logins   → CO2 + CO3 (Scheduling + Synchronization)
 *   [6] View Memory Pool    → CO4 (Memory Allocation Visual)
 *   [7] View Audit Log      → CO5 (File System)
 *   [8] Toggle Demo Mode    → Switch verbose/clean output
 *   [0] Exit
 * 
 * Demo Mode:
 *   ON  → Every internal OS operation is printed with CO labels
 *   OFF → Only results are shown (clean output)
 */

#include <iostream>
#include <string>
#include <limits>
#include "config.h"
#include "logger.h"
#include "auth.h"
#include "scheduler.h"
#include "memory.h"
#include "sync.h"
#include "filemanager.h"

// Current logged-in user state
static std::string currentUser = "";
static Role currentRole = Role::GUEST;
static bool isLoggedIn = false;

// Helper: Read a line of input safely
std::string readInput(const std::string& prompt) {
    std::cout << "  " << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

// Helper: Read role selection from user
Role readRole() {
    std::cout << "  Select role:\n";
    std::cout << "    [1] ADMIN\n";
    std::cout << "    [2] USER\n";
    std::cout << "    [3] GUEST\n";
    std::string choice = readInput("  Role choice: ");
    if (choice == "1") return Role::ADMIN;
    if (choice == "2") return Role::USER;
    return Role::GUEST;
}

// Display the main menu
void showMenu() {
    Logger::header("OS Authentication System");
    std::cout << std::endl;

    if (isLoggedIn) {
        std::cout << "  Logged in as: \033[1m" << currentUser
                  << "\033[0m (Role: " << roleToString(currentRole) << ")" << std::endl;
    } else {
        std::cout << "  Status: Not logged in" << std::endl;
    }

    std::cout << "  Demo Mode: " << (Logger::isDemoMode() ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m")
              << std::endl;
    std::cout << std::endl;

    std::cout << "  [1] Register User          (CO1 + CO5)" << std::endl;
    std::cout << "  [2] Login                   (CO1-CO5)" << std::endl;
    std::cout << "  [3] Logout                  (CO4 + CO5)" << std::endl;
    std::cout << "  [4] Admin Panel             (CO1)" << std::endl;
    std::cout << "  [5] Simulate Concurrent     (CO2 + CO3)" << std::endl;
    std::cout << "  [6] View Memory Pool        (CO4)" << std::endl;
    std::cout << "  [7] View Audit Log          (CO5)" << std::endl;
    std::cout << "  [8] Toggle Demo Mode" << std::endl;
    std::cout << "  [0] Exit" << std::endl;
    std::cout << std::endl;
}

// Option 1: Register a new user
void handleRegister() {
    Logger::header("User Registration");
    std::string username = readInput("Username: ");
    std::string password = readInput("Password: ");
    Role role = readRole();

    Auth::registerUser(username, password, role);
}

// Option 2: Login
void handleLogin(Scheduler& scheduler, MemoryPool& memPool) {
    Logger::header("User Login");

    if (isLoggedIn) {
        Logger::error("Already logged in as '" + currentUser + "'. Logout first.");
        return;
    }

    std::string username = readInput("Username: ");
    std::string password = readInput("Password: ");

    if (Auth::login(username, password, scheduler, memPool)) {
        // Update current session state
        UserRecord user;
        FileManager::loadUser(username, user);
        currentUser = username;
        currentRole = user.role;
        isLoggedIn = true;
    }
}

// Option 3: Logout
void handleLogout(MemoryPool& memPool) {
    if (!isLoggedIn) {
        Logger::error("Not logged in.");
        return;
    }

    if (Auth::logout(currentUser, memPool)) {
        currentUser = "";
        currentRole = Role::GUEST;
        isLoggedIn = false;
    }
}

// Option 4: Admin Panel
void handleAdminPanel() {
    Logger::header("Admin Panel");

    if (!isLoggedIn) {
        Logger::error("Please login first.");
        return;
    }

    // CO1: Check role-based permission
    if (!Auth::hasPermission(currentRole, "view_users")) {
        Logger::error("Access denied. ADMIN role required.");
        FileManager::writeAuditLog("ACCESS_DENIED: " + currentUser + " tried to access Admin Panel");
        return;
    }

    Auth::showAllUsers();
}

// Option 5: Simulate concurrent logins
void handleConcurrentSim(Scheduler& scheduler, MemoryPool& memPool) {
    SyncManager::simulateConcurrentLogins(scheduler, memPool);
}

// Option 6: View memory pool
void handleViewMemory(MemoryPool& memPool) {
    memPool.displayPool();
}

// Option 7: View audit log
void handleViewLog() {
    Logger::header("Audit Log (CO5: File System)");

    if (isLoggedIn && !Auth::hasPermission(currentRole, "view_logs")) {
        Logger::error("Access denied. USER or ADMIN role required.");
        return;
    }

    auto entries = FileManager::readAuditLog();
    if (entries.empty()) {
        Logger::info("Audit log is empty.");
        return;
    }

    std::cout << std::endl;
    for (const auto& entry : entries) {
        std::cout << "  " << entry << std::endl;
    }
    std::cout << std::endl;
}

// Option 8: Toggle demo mode
void handleToggleDemo() {
    bool current = Logger::isDemoMode();
    Logger::setDemoMode(!current);
    Logger::success("Demo mode: " + std::string(!current ? "ON" : "OFF"));
}

int main() {
    // Initialize the file system (CO5: create data directory and files)
    FileManager::initialize();

    // Initialize the scheduler (CO2: priority queue)
    Scheduler scheduler;

    // Initialize the memory pool (CO4: pre-allocate session blocks)
    MemoryPool memPool;

    Logger::success("System initialized. Demo mode is ON by default.\n");

    // Main event loop
    std::string choice;
    while (true) {
        showMenu();
        choice = readInput("Choose option: ");

        if (choice == "1")      handleRegister();
        else if (choice == "2") handleLogin(scheduler, memPool);
        else if (choice == "3") handleLogout(memPool);
        else if (choice == "4") handleAdminPanel();
        else if (choice == "5") handleConcurrentSim(scheduler, memPool);
        else if (choice == "6") handleViewMemory(memPool);
        else if (choice == "7") handleViewLog();
        else if (choice == "8") handleToggleDemo();
        else if (choice == "0") {
            Logger::success("System shutdown. Goodbye!");
            FileManager::writeAuditLog("SYSTEM_SHUTDOWN");
            break;
        }
        else {
            Logger::error("Invalid option. Try again.");
        }

        // Pause before showing menu again
        std::cout << std::endl;
        readInput("Press Enter to continue...");
    }

    return 0;
}
