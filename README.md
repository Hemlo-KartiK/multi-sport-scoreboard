# Multi-Sport Scoreboard

A modular C++ scoreboard application with a web-based GUI and a lightweight HTTP API. The project provides sport-specific scoring logic, CSV persistence, and an embedded HTTP server so scores can be viewed remotely via a simple web UI.

**What changed**: Project moved to a C++ codebase (`main.cpp`) and added an HTTP server (`ScoreboardServer.h`, `httplib.h`) plus persistence and archiving utilities (`ArchiveManager.h`, `scores.csv`). The README below reflects the current repository layout and build/run instructions.

**Highlights**
- **Web UI / HTTP Server**: Embedded server implemented in `ScoreboardServer.h` using the single-file `httplib.h`. The server serves `index.html` and exposes current scores.
- **Persistence**: Scores are stored/loaded from [scores.csv](scores.csv) and historical data is managed by `ArchiveManager.h`.
- **Multi-Sport Modules**: Sport-specific logic is organized in header modules.

**Supported sports (modules present)**
- [Badminton.h](Badminton.h)
- [Basketball.h](Basketball.h)
- [Cricket.h](Cricket.h)
- [Football.h](Football.h)
- [Sport.h](Sport.h) (shared interfaces and helpers)

**Other notable files**
- [ArchiveManager.h](ArchiveManager.h) : Archiving and score persistence helper.
- [ScoreboardServer.h](ScoreboardServer.h) : HTTP server wrapper and endpoints.
- [httplib.h](httplib.h) : Embedded single-header HTTP library used by the server.
- [index.html](index.html) : Minimal web client served by the server.
- [scores.csv](scores.csv) : Persistent CSV store for current scores.
- [server_out.txt](server_out.txt) : Example/server log output captured from a run.

## Getting Started

### Prerequisites

- A C++17 compatible compiler (MinGW/GCC on Windows, GCC/Clang on Linux/macOS)
- [CMake](https://cmake.org/) (version 3.14 or higher)

### Quick Start (Helper Scripts)

From the **project root directory**, you can build and launch the server in one step:

- **Windows:**
  ```powershell
  .\run.bat