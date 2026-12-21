@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
title Most Wanted - VC++ 7.1 - Win32
echo Building Most Wanted for Win32
echo If necessary the verified VC7.1 and DX9 tools will be downloaded.
echo.
"tools\python\python.exe" -I -B -u "tools\build.py" %*
set "rc=%errorlevel%"
echo.
if "%rc%"=="0" (echo Build complete. The file is in build\speed.exe.) else (echo Build failed. See the messages above and build\logs.)
popd
if not defined MW_NO_PAUSE pause
exit /b %rc%

