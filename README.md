# soccer_2d

This is a simple 2D soccer game currently under development, built using the **SFML (Simple and Fast Multimedia Library)** framework.


## Prerequisites

To build and run this project, you'll need the following:

* **CMake**
* **Ninja** build system (required due to C++ Modules)
* A modern C++ compiler that supports **C++23 Modules**

## Building the Project

This project uses CMake to configure the build. Due to the utilization of C++ Modules, the build process **must use the Ninja generator**.

### 1. Configure and Generate

Use the following commands from the root directory of the project to create the build directory and configure the project:

```bash
# Create the 'build' directory and configure CMake
cmake -G Ninja -S . -B build
```

### 2. Compile

```bash
cd build
ninja -j2
```
