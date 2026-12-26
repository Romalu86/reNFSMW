# reNFSMW

A C++ source reconstruction of Need for Speed: Most Wanted (2005) for PC.

The project restores the original game with a high degree of code
accuracy, preserving its gameplay, physics, graphics, audio and
multiplayer functionality.

**Status:** Stable Release

## Code Accuracy

The latest code comparison found no instruction differences in
**87.85%** of 21,952 tracked entries, including entries pending
further verification.

## Build

- Windows 10 or 11 x64.
- Microsoft Visual C++ 7.1.
- Win32 / x86, DirectX 9.

Run `build-vc71.bat` from the project directory.

The build script automatically downloads the required compiler and
SDKs if necessary. Portable Python is included.

Output: `build/speed.exe`

## Installation

Copy the compiled `speed.exe` into your game directory, replacing
the original executable. A backup is recommended.

Original game data is required.

Press **Alt+Enter** to toggle fullscreen and windowed mode.

## License

See [LICENSE](LICENSE) for copyright and third-party license notices.
