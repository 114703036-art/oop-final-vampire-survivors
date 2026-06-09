@echo off
setlocal
set PATH=C:\msys64\mingw64\bin;C:\Program Files\CMake\bin;%PATH%

cd /d "%~dp0"

if not exist build\build.ninja (
    echo [run.bat] First build - configuring CMake...
    cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
    if errorlevel 1 goto :error
)

echo [run.bat] Building...
cmake --build build
if errorlevel 1 goto :error

echo [run.bat] Launching VampireSurvivors...
build\VampireSurvivors.exe
goto :end

:error
echo [run.bat] BUILD FAILED.
pause
exit /b 1

:end
endlocal
