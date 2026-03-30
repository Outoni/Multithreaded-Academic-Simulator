#ifndef PROFESSOR_HPP
#define PROFESSOR_HPP

#include <mutex>
#include <condition_variable>

/**
 * @brief Shared resource structure representing the Professor.
 */
struct Professor {
    std::mutex mtx;
    std::condition_variable cv;
    bool is_busy = false;
};

#endif // PROFESSOR_HPP