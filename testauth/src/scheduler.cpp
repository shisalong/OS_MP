/*
 * scheduler.cpp - Implementation of Login Request Scheduler
 * 
 * CO2: Process Scheduling Algorithms
 * 
 * How the priority queue works:
 *   - Uses std::priority_queue with a custom comparator
 *   - The comparator ensures:
 *     1. Lower priority NUMBER goes first (Admin=1 before Guest=5)
 *     2. Same priority → earlier arrival goes first (FIFO / Round Robin)
 *   - This is a MIN-HEAP based on priority number
 * 
 * Real-world analogy:
 *   - Linux uses the Completely Fair Scheduler (CFS) with priority levels
 *   - Our scheduler is a simplified version of priority scheduling
 *   - The arrivalOrder field prevents starvation of same-priority requests
 * 
 * Display:
 *   Queue is shown as: [Admin:P1] → [User:P3] → [Guest:P5]
 *   This makes the scheduling order visible to the audience
 */

#include "scheduler.h"
#include "logger.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

const std::string SCH_BOLD  = "\033[1m";
const std::string SCH_RESET = "\033[0m";

Scheduler::Scheduler() : arrivalCounter(0) {
    Logger::demo(LogModule::SCHEDULER,
        "Scheduler initialized (Priority-Based + FIFO)",
        "CO2: Scheduling");
}

// CO2: Enqueue a login request into the priority queue
// The request is automatically placed in the correct position
// based on its priority — this is O(log n) insertion.
void Scheduler::enqueue(const std::string& username, Role role) {
    LoginRequest request;
    request.username = username;
    request.role = role;
    request.priority = roleToPriority(role);
    request.arrivalOrder = arrivalCounter++;

    requestQueue.push(request);

    Logger::demo(LogModule::SCHEDULER,
        "Enqueued: {" + username + ", Role: " + roleToString(role) +
        ", Priority: " + std::to_string(request.priority) + "}",
        "CO2: Priority Queue");

    // Show queue state after insertion
    if (Logger::isDemoMode()) {
        displayQueue();
    }
}

// CO2: Dequeue the highest-priority request
// This always returns the request with the LOWEST priority number
// (highest actual priority). O(log n) extraction from the heap.
LoginRequest Scheduler::dequeue() {
    LoginRequest request = requestQueue.top();
    requestQueue.pop();

    Logger::demo(LogModule::SCHEDULER,
        "Processing: " + request.username +
        " (Priority: " + std::to_string(request.priority) + ") ✓",
        "CO2: Dispatch");

    return request;
}

// CO2: Display the current queue state
// Since std::priority_queue doesn't support iteration,
// we copy it to a temporary vector for display purposes.
void Scheduler::displayQueue() const {
    updateSnapshot();

    if (displaySnapshot.empty()) {
        Logger::demo(LogModule::SCHEDULER, "Queue: [empty]", "CO2: Queue State");
        return;
    }

    std::string queueStr = "Queue: ";
    for (size_t i = 0; i < displaySnapshot.size(); i++) {
        const auto& req = displaySnapshot[i];
        queueStr += "[" + req.username + ":P" + std::to_string(req.priority) + "]";
        if (i < displaySnapshot.size() - 1) queueStr += " → ";
    }

    Logger::demo(LogModule::SCHEDULER, queueStr, "CO2: Queue State");
}

bool Scheduler::isEmpty() const {
    return requestQueue.empty();
}

int Scheduler::size() const {
    return (int)requestQueue.size();
}

void Scheduler::clear() {
    while (!requestQueue.empty()) requestQueue.pop();
    arrivalCounter = 0;
}

// Helper: Copy priority queue to vector for display
// We must copy because priority_queue only exposes top()
void Scheduler::updateSnapshot() const {
    displaySnapshot.clear();
    auto tempQueue = requestQueue; // Copy the queue
    while (!tempQueue.empty()) {
        displaySnapshot.push_back(tempQueue.top());
        tempQueue.pop();
    }
}
