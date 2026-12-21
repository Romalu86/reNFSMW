# Need for Speed: Most Wanted

C++ source project for Need for Speed: Most Wanted (2005). Requires the original game data.

The code comparison found no instruction differences in **87.7%** of 21,952 tracked entries. Functional parity has not been measured.

## Build

- Windows 10 or 11 x64.
- Visual C++ 7.1, Win32 / x86. Portable Python is included.

Extract the archive to a short path and run `build-vc71.bat`. The first build downloads the compiler and SDKs if needed.

The build produces `build/speed.exe`.

Python and Lua licenses are in `tools/python/LICENSE.txt` and `src/dependencies/lua-5.0.1/COPYRIGHT`.
