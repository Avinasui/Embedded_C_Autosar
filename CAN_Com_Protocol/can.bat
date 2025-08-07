echo off
gcc can_sender.c can_receiver.c can_main.c -o can.exe

if %errorlevel% neq 0 (
    echo Build failed!
) else (
    echo Build successful! 
    .\can.exe
)