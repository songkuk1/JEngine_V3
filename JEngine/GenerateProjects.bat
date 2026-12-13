@echo off
pushd "%~dp0"

set PREMAKE=
where premake5 >nul 2>nul && set PREMAKE=premake5
if not defined PREMAKE if exist "Tools\premake\premake5.exe" set PREMAKE=Tools\premake\premake5.exe

if not defined PREMAKE (
    echo [JEngine] premake5 not found.
    echo Add premake5.exe to PATH, or put it at Tools\premake\premake5.exe
    popd
    pause
    exit /b 1
)

%PREMAKE% vs2026
popd
pause
