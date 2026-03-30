/**
 * @file Student.cpp
 * @brief Implementation of the student thread logic and synchronization.
 */

#include "Student.hpp"
#include <iostream>
#include <chrono>
#include <thread>

// --- LOGGING MODES ---
// In a professional project, these could be moved to a shared config header
#define DEBUG
#define VERBOSE

/**
 * Definition of the global console mutex.
 * This ensures that only one thread can write to the output at a time,
 * preventing scrambled or overlapping text in the terminal.
 */
std::mutex console_mtx;

/**
 * @brief Logic for a single student thread.
 * * The student interacts with the professor in three distinct stages.
 * Access to the professor is managed via a mutex and a condition variable
 * to ensure thread safety and prevent busy-waiting.
 */
void student_thread(int id, Professor& prof) {

    /**
     * @brief Helper lambda to encapsulate the interaction logic.
     * Uses std::unique_lock to allow the condition variable to manage the mutex.
     */
    auto interact = [&](const std::string& stage_name, int duration_ms) {
        // We use unique_lock because it's required by condition_variable::wait
        std::unique_lock<std::mutex> lock(prof.mtx);

        // Wait until the professor is not busy.
        // The lambda predicate handles "spurious wakeups".
        prof.cv.wait(lock, [&] { return !prof.is_busy; });

        // Professor is now occupied by this student
        prof.is_busy = true;

        #ifdef VERBOSE
        {
            // Thread-safe console output using the global console_mtx
            std::lock_guard<std::mutex> cl(console_mtx);
            std::cout << "[VERBOSE] Student " << id << " started: " << stage_name << std::endl;
        }
        #endif

        // Simulate the actual time spent with the professor
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));

        #ifdef DEBUG
        {
            std::lock_guard<std::mutex> cl(console_mtx);
            std::cout << "[DEBUG] Student " << id << " completed: " << stage_name << std::endl;
        }
        #endif

        // Release the professor and notify the next waiting student
        prof.is_busy = false;
        prof.cv.notify_one();
    };

    // --- STUDENT WORKFLOW STEPS ---

    // 1. Initial Step
    interact("Picking up project topic", 50);

    // Independent work - Professor is free for others during this time
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // 2. Middle Step
    interact("Project consultation", 80);

    // Further independent refinement
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // 3. Final Step
    interact("Final defense and grading", 50);
}