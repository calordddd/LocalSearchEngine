# Local Search Engine

A fast, modular local PC search engine written in modern C++20. 

## Features (Phase 1 MVP)
- **Recursive Folder Scanning**: Scans directories recursively utilizing standard `std::filesystem`.
- **Fast Matching**: Maintains an internal index for rapid searching through files by keyword.
- **Console Interface**: Interactive CLI to enter keywords and instantly get results.

## Requirements
- C++20 compatible compiler (MSVC, GCC, Clang)
- CMake 3.20+

## Building the Project

1. Generate Build Files:
   ```bash
   cmake -B build
   ```
2. Build the Executable:
   ```bash
   cmake --build build --config Release
   ```

## Running
After building, run the executable:
```bash
./build/Release/LocalSearchEngine.exe
```
