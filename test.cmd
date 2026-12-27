@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /std:c17 /utf-8 /W3 /Fo:build\ /Fe:build\checks.exe tests\check.c player.c ranking.c
if errorlevel 1 exit /b 1
build\checks.exe
exit /b %errorlevel%
