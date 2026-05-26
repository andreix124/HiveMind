@echo off
REM Build and run script
call build.bat
if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%
echo Running sim.exe
.\sim.exe
echo Done.
pause
