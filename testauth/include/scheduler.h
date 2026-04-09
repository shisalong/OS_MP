/*
 * scheduler.h - Login Request Scheduler
 * 
 * CO2: Process Scheduling Algorithms
 * 
 * Purpose: Simulates how an OS schedules processes using a priority queue.
 *   Login requests are treated as "processes" that need CPU time.
 *   Each request has a priority based on the user's role:
 *     - ADMIN → Priority 1 (highest, processed first)
 *     - USER  → Priority 3
 *     - GUEST → Priority 5 (lowest, processed last)
 * 
 * Scheduling Algorithm: Priority-Based with Round Robin fallback
 *   - Requests are sorted by priority (lower number = higher priority)
 *   - Equal-priority requests are processed in FIFO order (Round Robin)
 *   - This mirrors how real OS schedulers work (e.g., Linux CFS)
 * 
 * The scheduler queue is visible in the CLI during demo mode,
 * showing the audience how requests are ordered and processed.
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <string>
#include <vector>
#include <queue>
#include "config.h"

// Represents a login request in the scheduler queue
// Analogous to a Process Control Block (PCB) in an OS
struct LoginRequest {
    std::string username;
    Role role;
    int priority;       // Lower number = higher priority
    int arrivalOrder;   // Used for FIFO ordering among same-priority requests
};

class Scheduler {
public:
    Scheduler();

    // Add a login request to the priority queue
    void enqueue(const std::string& username, Role role);

    // Process the next request (highest priority first)
    LoginRequest dequeue();

    // Display the current state of the queue
    void displayQueue() const;

    // Check if queue is empty
    bool isEmpty() const;

    // Get queue size
    int size() const;

    // Clear the queue
    void clear();

private:
    // Comparator: lower priority number = higher priority
    // If priorities are equal, earlier arrival goes first (FIFO)
    struct CompareRequest {
        bool operator()(const LoginRequest& a, const LoginRequest& b) {
            if (a.priority == b.priority)
                return a.arrivalOrder > b.arrivalOrder; // FIFO for same priority
            return a.priority > b.priority; // Lower number = higher priority
        }
    };

    // Priority queue — automatically sorts by priority
    std::priority_queue<LoginRequest, std::vector<LoginRequest>, CompareRequest> requestQueue;

    // Counter for arrival order (ensures FIFO among same-priority)
    int arrivalCounter;

    // Snapshot of queue for display (priority_queue doesn't support iteration)
    mutable std::vector<LoginRequest> displaySnapshot;
    void updateSnapshot() const;
};

#endif // SCHEDULER_H
