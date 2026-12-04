@echo off
setlocal

cd /d "%~dp0"

if not exist "src\main.cpp" goto :wrong_folder
if not exist "include\App.h" goto :wrong_folder

where g++ >nul 2>&1
if not errorlevel 1 goto :build_gcc
where cl >nul 2>&1
if not errorlevel 1 goto :build_msvc

echo No C++17 compiler was found.
echo Install MSYS2 / MinGW-w64 and add g++ to PATH,
echo or open this folder in a Visual Studio Developer Command Prompt.
echo.
echo MSYS2 instructions: https://www.msys2.org/
goto :error

:build_gcc
echo Building Numerical Integration with g++...
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude src\main.cpp src\App.cpp src\Expression.cpp src\Integration.cpp src\Examples.cpp src\Results.cpp src\Tests.cpp -o numerical_integration.exe
if errorlevel 1 goto :build_failed
goto :run

:build_msvc
echo Building Numerical Integration with Visual Studio C++...
cl /nologo /std:c++17 /EHsc /O2 /Iinclude src\main.cpp src\App.cpp src\Expression.cpp src\Integration.cpp src\Examples.cpp src\Results.cpp src\Tests.cpp /Fe:numerical_integration.exe
if errorlevel 1 goto :build_failed
goto :run

:run
echo.
echo Build successful! Starting the program...
echo.
"%~dp0numerical_integration.exe" %*
set "APP_EXIT=%ERRORLEVEL%"
echo.
if not "%APP_EXIT%"=="0" echo Program exited with code %APP_EXIT%.
pause
exit /b %APP_EXIT%

:wrong_folder
echo ERROR: Put run_windows.bat in the Numerical_Integration folder,
echo next to the src and include folders.
goto :error

:build_failed
echo.
echo ERROR: Compilation failed. Review the compiler messages above.

:error
echo.
pause
exit /b 1
