@echo off
cmake -G "MinGW Makefiles" -B build
if %errorlevel% neq 0 exit /b %errorlevel%
cmake --build build
if %errorlevel% neq 0 exit /b %errorlevel%
.\build\scoreboard.exe
