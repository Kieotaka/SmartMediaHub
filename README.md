# Smart Media Hub

Smart Media Hub is a C++ application for intelligent
file management and media processing.

## Project information

- Language: C++17
- Build system: CMake
- Compiler: GCC
- Testing: Google Test
- Version: 0.1.0

## Features

Planned features:

- Media file management
- Playlist management
- Generic repositories
- Task management
- PostgreSQL database integration
- ORM using ODB
- Image processing using OpenCV
- Multithreaded file search
- FLTK graphical interface

## Build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug

cmake --build build
```

## Run

```bash
./build/SmartMediaHub.exe
```

## Run tests

```bash
ctest --test-dir build --output-on-failure
```

## Project status

Currently in active development.
