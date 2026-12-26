@echo off
setlocal
pushd "%~dp0" || exit /b 1
cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A x64 -DFLIGHT_HOST_TESTS=ON
if errorlevel 1 goto failed
cmake --build build-msvc --config Release --parallel
if errorlevel 1 goto failed
ctest --test-dir build-msvc -C Release --output-on-failure
if errorlevel 1 goto failed
if not exist "build-msvc\Release\Superman.asi" goto failed
echo Built and tested: build-msvc\Release\Superman.asi
popd
exit /b 0
:failed
echo Build or tests failed.
popd
exit /b 1
