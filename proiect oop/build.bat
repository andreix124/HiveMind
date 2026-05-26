@echo off
REM Build script for proiect oop
echo Compiling...
g++ -std=c++17 -I include source/Sim.cpp source/Selector.cpp source/Report.cpp source/Map.cpp source/main.cpp source/ConfigIO.cpp source/BFS.cpp source/Agent.cpp -o sim.exe
if %ERRORLEVEL% neq 0 (
  echo Compilation failed.
  pause
  exit /b %ERRORLEVEL%
)
echo Compilation succeeded: sim.exe created.
exit /b 0
