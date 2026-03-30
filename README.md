# Multithreaded Academic Simulation

## Project Description
This project is a high-performance C++ simulation of an academic environment where multiple students interact with a professor. It demonstrates advanced multithreading concepts, focusing on **thread synchronization**, **resource contention**, and **safe I/O operations** in a concurrent system.

The simulation executes in 10 sequential batches, each involving a group of student threads competing for access to a single shared "Professor" resource.

## Key Technical Features
* **Thread Synchronization**: Implementation of `std::mutex` and `std::condition_variable` to manage exclusive access and prevent race conditions.
* **Thread Management**: Use of `std::thread`, `std::vector` for thread storage, and `std::ref` for safe resource injection.
* **RAII Pattern**: Consistent use of `std::lock_guard` and `std::unique_lock` for automated and safe resource management.
* **Modular Architecture**: Clean separation of concerns with dedicated headers (`.hpp`) and implementation files (`.cpp`).
* **Thread-Safe Logging**: A global console mutex prevents text interleaving during concurrent output.

## Project Structure
* `main.cpp` - Simulation orchestrator and entry point.
* `Student.cpp / .hpp` - Student thread logic and lifecycle management.
* `Professor.hpp` - Definition of the shared resource structure.
* `CMakeLists.txt` - Build configuration.

## Verification & Stability
The application has been rigorously tested using **Valgrind** tools to ensure industry-standard stability:
1.  **Helgrind**: Verified for thread safety (0 data races detected).
2.  **Memcheck**: Verified for memory integrity (0 memory leaks).

## How to Build and Run

### Using CMake (Recommended)
```bash
mkdir build && cd build
cmake ..
make
./Multithreaded_Academic_Simulator