@echo off
REM Compiles the project to a Linux binary using WSL + g++.
REM Run this from Windows by double-clicking or: linux_compiler.bat

wsl bash -c "cd GameTemplate && sed -i 's/\r//' game/config/* 2>/dev/null; g++ -o GameTemplate src/*.cpp CommonLib/src/*.cpp -ICommonLib/include -std=c++20 -Os -DNDEBUG -DLOG_PROTO -fpermissive -static"

if %errorlevel%==0 (
  echo.
  echo Build succeeded: GameTemplate/GameTemplate
) else (
  echo.
  echo Build FAILED.
)
pause
