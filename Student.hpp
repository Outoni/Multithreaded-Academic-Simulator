#ifndef STUDENT_HPP
#define STUDENT_HPP

#include "Professor.hpp"
#include <mutex>

// Global mutex for synchronized console output
extern std::mutex console_mtx;

/**
 * @brief Simulates a student's workflow and interactions with the professor.
 */
void student_thread(int id, Professor& prof);

#endif // STUDENT_HPP