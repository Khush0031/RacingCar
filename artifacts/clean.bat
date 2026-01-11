@echo off
if exist build (
    rmdir /s /q build
    echo Build artifacts cleaned.
) else (
    echo No build artifacts found.
)
pause
