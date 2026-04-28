# BasicCableTests

A C++ testing suite designed to verify REST API functions for CableType entities. This project utilizes **Catch2** for the testing framework.

## Project Structure

The project is organized into a clean directory structure to separate interface definitions from implementation logic:

* **Mock/**: Contains all `.hpp` header files, including mock response generators and data structures.
* **Test/**: Contains all `.cpp` source files where the actual test cases and logic reside.
* **CMakeLists.txt**: The main configuration file for building the project.

## Dependencies

This project leverages CMake's `FetchContent` module to automatically download and manage the following dependencies:
* **Catch2 (v3.6.0)**: A modern, C++-native test framework.
* **nlohmann_json (v3.11.3)**: A high-integration JSON library for C++.

## How to Build

Follow these steps to configure and compile the project using CMake:

```bash
# Configure the project and create the build directory
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

# Compile the project
cmake --build build

## How to Run

Follow these steps run the test

```bash
# move to build directory and run the test binary created
cd build
./cable_tests -v normal --success