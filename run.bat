@echo off
setlocal

cd /d "%~dp0"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo Visual Studio 2022 Build Tools were not found.
    echo Install them with:
    echo winget install --id Microsoft.VisualStudio.2022.BuildTools --override "--wait --passive --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
    pause
    exit /b 1
)

for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%I"

if not defined VSINSTALL (
    echo The Visual C++ build tools are not installed.
    pause
    exit /b 1
)

call "%VSINSTALL%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 (
    echo Failed to initialize the Visual Studio environment.
    pause
    exit /b 1
)

cmake -E remove_directory "%~dp0build\windows-debug"
cmake --preset windows-debug
if errorlevel 1 goto failed

cmake --build --preset windows-debug
if errorlevel 1 goto failed

ctest --preset windows-debug -C Debug
if errorlevel 1 echo WARNING: Tests could not execute. The test binary may be blocked by Windows Application Control.

echo.
echo Starting PocketCore...
".\build\windows-debug\Debug\PocketCore.exe"
exit /b 0

:failed
echo.
echo PocketCore build or test failed.
pause
exit /b 1
