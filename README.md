# Local Search Engine

A fast, modular local PC search engine written in modern C++20. 

## Features (Phase 1 MVP)
- **Recursive Folder Scanning**: Scans directories recursively utilizing standard `std::filesystem`.
- **Fast Matching**: Maintains an internal index for rapid searching through files by keyword.
- **Console Interface**: Interactive CLI to enter keywords and instantly get results.

## Requirements
- **Git** for downloading the code
- **C++20 compatible compiler**. On Windows, we recommend installing the [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2022) and selecting the **"Desktop development with C++"** workload.
- **CMake 3.20+**

## Local PC Setup & Installation

1. **Clone the repository**
   Open your terminal (PowerShell, Command Prompt, or Git Bash) and run:
   ```bash
   git clone https://github.com/calordddd/LocalSearchEngine.git
   cd LocalSearchEngine
   ```

2. **Generate Build Files**
   Use CMake to configure the build environment:
   ```bash
   cmake -B build
   ```
   *(Note: If you run into compiler errors on Windows, run this inside the "x64 Native Tools Command Prompt for VS" or use the VS Code CMake Tools extension).*

3. **Build the Executable**
   Compile the code into an executable:
   ```bash
   cmake --build build --config Release
   ```

## Running
After a successful build, run the executable right from your terminal:
```bash
./build/Release/LocalSearchEngine.exe
```
