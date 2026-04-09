/*
 * logger.cpp - Implementation of Colored CLI Logger
 * 
 * How it works:
 *   - Uses ANSI escape codes to colorize terminal output
 *   - Each LogModule gets a unique color and tag prefix
 *   - demo() calls are suppressed when demo mode is OFF
 *   - CO labels (e.g., "CO2: Scheduling") are appended when provided
 * 
 * ANSI Color Reference:
 *   \033[31m = Red, \033[32m = Green, \033[33m = Yellow,
 *   \033[34m = Blue, \033[35m = Magenta, \033[36m = Cyan,
 *   \033[0m  = Reset to default
 */

#include "logger.h"
#include <iostream>
#include <iomanip>

// ANSI color codes
const std::string RESET   = "\033[0m";
const std::string RED     = "\033[31m";
const std::string GREEN   = "\033[32m";
const std::string YELLOW  = "\033[33m";
const std::string BLUE    = "\033[34m";
const std::string MAGENTA = "\033[35m";
const std::string CYAN    = "\033[36m";
const std::string WHITE   = "\033[37m";
const std::string BOLD    = "\033[1m";

// Demo mode flag — controls verbose output
static bool demoModeEnabled = true;

// Returns the colored tag string for each module
static std::string getModuleTag(LogModule module) {
    switch (module) {
        case LogModule::AUTH:      return CYAN    + "[AUTH]     " + RESET;
        case LogModule::SCHEDULER: return YELLOW  + "[SCHEDULER]" + RESET;
        case LogModule::SYNC:      return MAGENTA + "[SYNC]     " + RESET;
        case LogModule::MEMORY:    return BLUE    + "[MEMORY]   " + RESET;
        case LogModule::FILEMGR:   return WHITE   + "[FILE]     " + RESET;
        case LogModule::SYSTEM:    return GREEN   + "[SYSTEM]   " + RESET;
        default:                   return "[UNKNOWN]  ";
    }
}

void Logger::setDemoMode(bool enabled) {
    demoModeEnabled = enabled;
}

bool Logger::isDemoMode() {
    return demoModeEnabled;
}

// demo() — Only prints when demo mode is ON
// This is the key function for the presentation: it shows
// each internal OS operation with its module tag and CO label.
void Logger::demo(LogModule module, const std::string& message, const std::string& coLabel) {
    if (!demoModeEnabled) return;

    std::cout << "  " << getModuleTag(module) << " " << message;
    if (!coLabel.empty()) {
        // CO label shown in dim text on the right
        std::cout << "  " << BOLD << "(" << coLabel << ")" << RESET;
    }
    std::cout << std::endl;
}

void Logger::info(const std::string& message) {
    std::cout << "  " << message << std::endl;
}

void Logger::success(const std::string& message) {
    std::cout << "  " << GREEN << "✅ " << message << RESET << std::endl;
}

void Logger::error(const std::string& message) {
    std::cout << "  " << RED << "❌ " << message << RESET << std::endl;
}

void Logger::separator() {
    std::cout << BOLD << "  ========================================" << RESET << std::endl;
}

void Logger::header(const std::string& title) {
    std::cout << std::endl;
    separator();
    std::cout << BOLD << "   " << title << RESET << std::endl;
    separator();
}
