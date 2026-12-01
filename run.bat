@echo off
echo Assembling x86-64 code...
nasm -f win64 acceleration.asm -o acceleration.obj
if %errorlevel% neq 0 (
    echo NASM assembly failed!
    pause
    exit /b %errorlevel%
)

echo Compiling and linking C driver...
gcc cfile.c acceleration.obj -o cfile.exe
if %errorlevel% neq 0 (
    echo GCC compilation failed!
    pause
    exit /b %errorlevel%
)

echo Running program...
echo.
cfile.exe
echo.
pause