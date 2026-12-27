@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul
if errorlevel 1 (
  echo Open the x64 Native Tools Command Prompt for Visual Studio and try again.
  exit /b 1
)
if not exist build mkdir build
cl /nologo /std:c17 /utf-8 /W3 /O2 /Fo:build\ /Fe:build\ImDrunk.exe main.c player.c ranking.c /link winmm.lib user32.lib
if errorlevel 1 exit /b 1
echo Run build\ImDrunk.exe from this directory.
