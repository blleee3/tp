@echo off
setlocal
cd /d "%~dp0"

rem Use the compiler from PATH, or look in the usual places
where g++ >nul 2>nul
if errorlevel 1 set "PATH=C:\msys64\ucrt64\bin;C:\Program Files\CodeBlocks\MinGW\bin;%PATH%"
where g++ >nul 2>nul
if errorlevel 1 (
    echo Compiler g++ was not found. Install MinGW-w64, for example from https://www.msys2.org
    goto :failed
)

set "GTEST_VERSION=1.15.2"
set "GTEST_DIR=build\googletest-%GTEST_VERSION%"
set "GTEST_URL=https://github.com/google/googletest/archive/refs/tags/v%GTEST_VERSION%.zip"
set "GTEST_INC=-I%GTEST_DIR%\googletest\include -I%GTEST_DIR%\googletest -I%GTEST_DIR%\googlemock\include -I%GTEST_DIR%\googlemock"

if not exist "%GTEST_DIR%\googletest\include\gtest\gtest.h" (
    if not exist build mkdir build
    echo Downloading GoogleTest %GTEST_VERSION% ...
    "%SystemRoot%\System32\curl.exe" -L -sS -o build\googletest.zip "%GTEST_URL%" || goto :download_failed
    "%SystemRoot%\System32\tar.exe" -xf build\googletest.zip -C build || goto :failed
    del build\googletest.zip
)

if not exist build\gtest-all.o (
    echo Building GoogleTest, this happens only once ...
    g++ -std=c++17 -w %GTEST_INC% -c "%GTEST_DIR%\googletest\src\gtest-all.cc" -o build\gtest-all.o || goto :failed
    g++ -std=c++17 -w %GTEST_INC% -c "%GTEST_DIR%\googlemock\src\gmock-all.cc" -o build\gmock-all.o || goto :failed
)

echo Building laba6 ...
g++ -std=c++17 -Wall %GTEST_INC% main.cpp TransferService.cpp TransferServiceTest.cpp build\gtest-all.o build\gmock-all.o -o build\laba6.exe -lpthread || goto :failed
if not exist build\laba6.exe goto :failed

echo.
build\laba6.exe
set "RESULT=%ERRORLEVEL%"
echo.
pause
exit /b %RESULT%

:download_failed
echo.
echo Could not download GoogleTest. Check the internet connection.
goto :failed

:failed
echo.
echo BUILD FAILED. Read the messages above.
pause
exit /b 1
