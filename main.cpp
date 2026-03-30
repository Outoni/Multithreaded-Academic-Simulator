/**
* @file main.cpp
 * @brief Main entry point for the Academic Process Simulation.
 * * This file coordinates the simulation batches. The logic for students
 * and the professor's structure are defined in separate modules.
 * * @author Twoje Imię
 * @date 2024
 */

#include <iostream>
#include <vector>
#include <thread>
#include <functional> // dla std::ref

// Nagłówki Twoich nowych modułów
#include "Professor.hpp"
#include "Student.hpp"

/**
 * @brief Runs a single iteration (batch) of the simulation.
 */
void run_zso_batch(int student_count) {
    Professor prof;
    std::vector<std::thread> students;

    // Tworzenie wątków studentów - funkcja student_thread jest w Student.cpp
    for (int i = 0; i < student_count; ++i) {
        students.emplace_back(student_thread, i + 1, std::ref(prof));
    }

    // Oczekiwanie na zakończenie wszystkich studentów w tej serii
    for (auto& t : students) {
        if (t.joinable()) {
            t.join();
        }
    }
}

int main() {
    const int TOTAL_ITERATIONS = 10;
    const int STUDENTS_PER_BATCH = 5;

    std::cout << "Starting Academic Simulation (" << TOTAL_ITERATIONS << " batches)...\n";

    for (int i = 0; i < TOTAL_ITERATIONS; ++i) {
        // Nagłówek serii - używamy muteksu zdefiniowanego w Student.hpp/cpp
        {
            std::lock_guard<std::mutex> cl(console_mtx);
            std::cout << "\n>>> === Batch No. " << i + 1 << " === <<<\n";
        }

        run_zso_batch(STUDENTS_PER_BATCH);
    }

    std::cout << "\nSimulation completed successfully. All threads joined.\n";
    return 0;
}