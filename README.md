# Multi-Sport Scoreboard

A modular C++ scoreboard application with a web-based GUI and a lightweight HTTP API. The project provides sport-specific scoring logic, CSV persistence, and an embedded HTTP server so scores can be viewed remotely via a simple web UI.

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

- A C++17 compatible compiler (MinGW/GCC on Windows, GCC/Clang on Linux/macOS)
- [CMake](https://cmake.org/) (version 3.16 or higher)

### Quick Start (Helper Scripts)

From the **project root directory**, you can build and launch the server in one step:

- **Windows:**
  ```powershell
  .\run.bat
  ```
- **Linux / macOS:**
  ```bash
  ./run.sh
  ```

### Manual Build & Run

> **Important:** Always run the compiled executable from the **project root directory** (not from inside `build/`). The server looks for `public/index.html` and `scores.csv` relative to the project root—running it from `build/` will cause the frontend UI to fail to load.

#### Windows (MinGW)
1. Configure and build:
   ```powershell
   cmake -G "MinGW Makefiles" -B build
   cmake --build build
   ```
2. Run from the project root:
   ```powershell
   .\build\scoreboard.exe
   ```

#### Linux / macOS
1. Configure and build:
   ```bash
   cmake -G "Unix Makefiles" -B build
   cmake --build build
   ```
2. Run from the project root:
   ```bash
   ./build/scoreboard
   ```

Notes:
- CMake automatically links `ws2_32` and defines `_WIN32_WINNT=0x0A00` on Windows, and links `pthread` on Linux/macOS for `httplib.h`.
- The server serves `public/index.html`; open the URL printed by the program (`http://localhost:8080`) in your browser to access the web UI.
- The program writes logs to `server_out.txt` and updates `scores.csv` as games progress.

### Running Tests

The project uses [Catch2](https://github.com/catchorg/Catch2) for unit testing and CTest to discover and run the tests.

From the project root directory:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The test suite covers:

- **Cricket:** Scoring, wickets, all-out conditions, innings transitions, run chases, and overs/ball-counting boundaries.
- **Badminton:** Scoring, win-by-two rules, deuce situations, and the 30-point cap.
- **Basketball:** One-, two-, and three-point scoring, mixed scoring events, and win conditions.
- **Football:** Goal scoring, win conditions, and behavior after game completion.
- **ArchiveManager:** CSV persistence, history retrieval, repeated save/load cycles, and malformed CSV handling.

## HTTP Endpoints

- **GET /scores**: Returns the current active game's data as JSON (`application/json`). If no game is active returns `{}`.
- **POST /start**: Start a new game. Accepts form or query parameters: `sport` (Cricket|Football|Basketball|Badminton), `team1`, `team2`, optional `tossWin`, `choice`. Archives any previous active game before starting a new one.
- **POST /update**: Update the active game's score. Parameters: `team` (team name) and `points` (integer). Returns updated game JSON. If the game ends, it is archived automatically.
- **POST /nextphase**: Advance to the next phase (used for Cricket innings). Returns JSON status `{"status":"ok"}` on success.
- **GET /abandon**: Abandon the current game and archive it with remark `Abandoned`.
- **GET /history**: Returns archived games as JSON (reads from `scores.csv`).

- Default server address: `http://localhost:8080`. `src/main.cpp` launches the default browser automatically shortly after startup.

## Development Notes

- The main entry is `src/main.cpp` and sport logic resides in the corresponding `include/` and `src/` files. The design favors small, focused modules for each sport and a thin server wrapper to present scores via HTTP.
- To add a new sport: implement new header and source files in `include/` and `src/` following the interface patterns in `include/Sport.h` and register it in `src/main.cpp`.

## Troubleshooting

- If build fails with socket-related errors on Windows, ensure MinGW's `libws2_32` is available and CMake is linking `ws2_32`.
- If the web UI shows a connection/frontend error, make sure you launched `./build/scoreboard` (or `.\build\scoreboard.exe`) from the **project root folder** where `public/index.html` is located, and check `server_out.txt` for any error messages.