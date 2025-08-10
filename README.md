# FlashBeat OBS Plugin (source + build scripts)

This archive contains source code, CMake configuration, and build scripts to produce a Windows DLL for an OBS plugin that creates screen flashes in time with microphone audio peaks.

**Important:** I cannot compile binaries in this environment. This package gives you everything needed to build a DLL locally or in CI (GitHub Actions). See instructions below.

## Contents
- `src/flashbeat.cpp` — plugin source code (C++) using libobs plugin API (simple RMS-based peak detection + overlay flash).
- `CMakeLists.txt` — CMake configuration to find libobs and build a module.
- `build.ps1` — PowerShell script to build with Visual Studio (x64).
- `build.sh` — Linux/macOS build script (useful for cross-compilation / testing).
- `.github/workflows/build.yml` — GitHub Actions workflow that builds on Windows and publishes the artifact.

## Build (Windows - Visual Studio, one-click)
1. Install Visual Studio with Desktop development with C++ workload.
2. Install OBS Studio and the OBS development headers (on Windows, installing OBS by default includes development headers in `C:\Program Files\obs-studio\libobs`—you may need to point CMake to the right location).
3. Open PowerShell in the archive root and run:
   ```powershell
   .\build.ps1
   ```
4. The compiled `flashbeat.dll` will be placed in `build/Release/` (or `build/RelWithDebInfo` depending on configuration).
5. Copy the DLL into `%APPDATA%\obs-studio\plugins\` or `C:\Program Files\obs-studio\obs-plugins\64bit\` depending on your OBS installation.

## Build in GitHub Actions
The provided workflow builds the DLL on Windows and stores it as an artifact. You can create a repository, push these files, and the Actions run will produce `flashbeat.dll`.

## Limitations & Safety
- The plugin's audio processing is a simple RMS peak detector tuned for demonstration. You will likely want to tweak `threshold` and smoothing parameters for robust beat detection.
- The code is provided as-is. If you want, I can help tune it or adapt it to be a filter instead of an input source.
