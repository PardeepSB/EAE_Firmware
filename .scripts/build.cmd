@echo off
REM Build and run the cooling_system program .\build.cmd [setpoint]

set "ROOT=%CD%"
REM Place build files in build folder
set "BUILD=%ROOT%\build"

REM Create the build folder if it doesn't exist.
if not exist "%BUILD%" (
    mkdir "%BUILD%"
)

REM Switch to build folder
pushd "%BUILD%"

REM Run cmake with g++ and Unix makefiles
cmake -G "Unix Makefiles" -DCMAKE_CXX_COMPILER=g++ "%ROOT%"

REM Build the project (program and tests)
cmake --build . --config debug
ctest --output-on-failure
popd

REM Run the program if it exists
if exist "build\cooling_system.exe" (
    if "%1"=="" (
        echo Running cooling_system.exe
        .\build\cooling_system.exe
    ) else (
        echo Running cooling_system.exe with setpoint: %1degC
        .\build\cooling_system.exe %1
    )
) else (
    echo Executable not found.
)
