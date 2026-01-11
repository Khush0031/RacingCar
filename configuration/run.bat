@echo off
if exist build\Release\RacingCar.exe (
    build\Release\RacingCar.exe
) else (
    echo Executable not found. Please run build.bat first.
    pause
)
