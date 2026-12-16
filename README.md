# Multi-Sport Scoreboard

A modular C++ scoreboard application with a web-based GUI and a lightweight HTTP API.

**Highlights**
- **Web UI / HTTP Server**: Embedded server implemented in `include/ScoreboardServer.h` and `src/ScoreboardServer.cpp` using the single-file `third_party/httplib.h`. The server serves `public/index.html` and exposes current scores.
- **Persistence**: Scores are stored/loaded from `scores.csv` and historical data is managed by `include/ArchiveManager.h` and `src/ArchiveManager.cpp`.
- **Multi-Sport Modules**: Sport-specific logic is organized in `include/` and `src/` modules.

**Supported sports (modules present)**
- `include/Badminton.h` / `src/Badminton.cpp`
- `include/Basketball.h` / `src/Basketball.cpp`
- `include/Cricket.h` / `src/Cricket.cpp`
- `include/Football.h` / `src/Football.cpp`
- `include/Sport.h` / `src/Sport.cpp` (shared interface)

**Project Structure**
- `include/` : Header declarations.
- `src/` : Source implementation files.
- `third_party/` : External dependencies (e.g., `httplib.h`).
- `public/` : Frontend assets (e.g., `index.html`).

## Getting Started

### Prerequisites
- A C++17 compliant compiler (GCC/MinGW on Windows, Linux, or macOS).

- A C++17 compatible compiler (MinGW/GCC on Windows, GCC/Clang on Linux/macOS)
- [CMake](https://cmake.org/) (version 3.14 or higher)

### Quick Start (Helper Scripts)

From the **project root directory**, you can build and launch the server in one step:

- **Windows:**
  ```powershell
  .\run.bat
