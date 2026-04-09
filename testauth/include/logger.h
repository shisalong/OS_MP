/*
 * logger.h - Colored CLI Output Logger
 * 
 * Purpose: Provides formatted, color-coded console output that labels
 *          each operation with its corresponding CO and OS concept.
 *          Supports a "demo mode" toggle — when ON, every internal
 *          step is printed; when OFF, only results are shown.
 * 
 * Why this matters: During the demo, the audience needs to SEE which
 *          OS concept is being demonstrated at each step. This module
 *          makes that visible through colored tags like [SCHEDULER],
 *          [SYNC], [MEMORY], [FILE], [AUTH].
 * 
 * Uses ANSI escape codes for colors — works on Mac Terminal,
 * Windows Terminal, and most modern terminals.
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <string>

// Module tags used in log output
enum class LogModule {
    AUTH,       // Authentication operations (CO1)
    SCHEDULER,  // Process scheduling (CO2)
    SYNC,       // Synchronization (CO3)
    MEMORY,     // Memory allocation (CO4)
    FILEMGR,    // File system operations (CO5)
    SYSTEM      // General system messages
};

namespace Logger {
    // Toggle demo mode — when ON, verbose OS-concept logs are printed
    void setDemoMode(bool enabled);
    bool isDemoMode();

    // Core logging functions
    // demo() only prints when demo mode is ON
    // info() always prints
    // success() prints green success messages
    // error() prints red error messages
    void demo(LogModule module, const std::string& message, const std::string& coLabel = "");
    void info(const std::string& message);
    void success(const std::string& message);
    void error(const std::string& message);

    // Prints a horizontal separator line
    void separator();

    // Prints the main menu header
    void header(const std::string& title);
}

#endif // LOGGER_H
