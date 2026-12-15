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

## Build

Run the following commands from the project root.

### Windows / MinGW

```powershell
g++ -std=c++17 -pthread -Iinclude -Ithird_party src/*.cpp -o main.exe -lws2_32 -D_WIN32_WINNT=0x0A00
```

### Linux / macOS

```bash
g++ -std=c++17 -pthread -Iinclude -Ithird_party src/*.cpp -o main
```

## Run

### Windows

```powershell
.\main.exe
```

### Linux / macOS

```bash
./main
```

- The server serves `public/index.html` regardless of the launch directory.
- The program updates `scores.csv` as games progress.

## HTTP Endpoints

- **GET /scores**: Returns the current active game's data as JSON (`application/json`). If no game is active returns `{}`.
- **POST /start**: Start a new game. Accepts form or query parameters: `sport` (Cricket|Football|Basketball|Badminton), `team1`, `team2`, optional `tossWin`, `choice`. Archives any previous active game before starting a new one.
- **POST /update**: Update the active game's score. Parameters: `team` (team name) and `points` (integer). Returns updated game JSON. If the game ends, it is archived automatically.
- **POST /nextphase**: Advance to the next phase (used for Cricket innings). Returns JSON status `{"status":"ok"}` on success.
- **GET /abandon**: Abandon the current game and archive it with remark `Abandoned`.
- **GET /history**: Returns archived games as JSON (reads from `scores.csv`).

- Default server address: `http://localhost:8080`. `src/main.cpp` launches the default browser automatically shortly after startup.

## Development Notes

- The main entry point is `src/main.cpp`, and sport logic resides in the corresponding implementation files in `src/`, with declarations in `include/`. The design favors small, focused modules and a thin server wrapper to present scores via HTTP.
- To add a new sport: implement a new class following the interface patterns in `include/Sport.h` and register it in the appropriate server logic.

## Troubleshooting

- If build fails with socket-related errors on Windows, ensure MinGW's `libws2_32` is available and that you are passing `-lws2_32`.
- If the web UI does not load, check `server_out.txt` for the bound port and any error messages.