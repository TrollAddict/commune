# Commune

A cozy commune-building game in C++20 and [SFML 3.1](https://www.sfml-dev.org/).

![Build](../../actions/workflows/build.yml/badge.svg)

CMake downloads and compiles SFML the first time you configure, so you don't install SFML yourself. The same project builds on **Windows** (MSVC) and **Linux** (GCC/Clang), and every push is built on both by GitHub Actions.

---

## Contents
- [Windows setup](#windows-setup)
- [Linux setup](#linux-setup)
- [Working in VS Code (both platforms)](#working-in-vs-code-both-platforms)
- [Building from the command line](#building-from-the-command-line)
- [Moving between your Windows and Linux machines](#moving-between-your-windows-and-linux-machines)
- [Project layout](#project-layout)
- [Controls](#controls-prototype)
- [Troubleshooting](#troubleshooting)

---

## Windows setup

### 1. Install the C++ compiler
Install **Visual Studio 2026** (or 2022) Community from https://visualstudio.microsoft.com/downloads/. In the installer, tick the **"Desktop development with C++"** workload. That gives you:
- the MSVC compiler (`cl.exe`)
- CMake and Ninja
- the Windows SDK

If you'll only ever use VS Code, you can install the smaller **Build Tools for Visual Studio** instead, with the same workload.

### 2. Install Git and VS Code
- **Git for Windows:** https://git-scm.com/download/win. The defaults are fine.
- **VS Code:** https://code.visualstudio.com/

Or install both from PowerShell:
```powershell
winget install Git.Git Microsoft.VisualStudioCode
```

### 3. Clone the repo
```powershell
git clone https://github.com/<you>/commune.git
cd commune
code .
```
Then continue with [Working in VS Code](#working-in-vs-code-both-platforms).

> **Using the Visual Studio IDE instead?** Use File → Open → Folder and pick the repo. Visual Studio reads `CMakePresets.json`, so choose **Windows Debug** in the toolbar, set `commune.exe` as the startup item, and press F5.

---

## Linux setup

These commands are for Ubuntu 24.04 and Debian; other distributions need the equivalent packages.

### 1. Install the compiler, tools and SFML's system dependencies
```bash
sudo apt install build-essential cmake git ninja-build gdb \
  libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev \
  libharfbuzz-dev libflac-dev libvorbis-dev libgl1-mesa-dev libegl1-mesa-dev
```
You need CMake 3.28 or newer (`cmake --version`). On older releases, run `pip install cmake` or get it from https://cmake.org/download.

### 2. Install VS Code
Download the `.deb` from https://code.visualstudio.com/ and run:
```bash
sudo apt install ./code_*.deb
```
This also adds Microsoft's apt repository, so VS Code updates with the rest of your system. Prefer the `.deb` over the Snap, because the Snap sandbox can interfere with compilers and debuggers.

### 3. Clone the repo
```bash
git clone https://github.com/<you>/commune.git
cd commune
code .
```

---

## Working in VS Code (both platforms)

1. **Trust the folder** when prompted, and click **Install** when VS Code offers the recommended extensions: *C/C++* and *CMake Tools*.
2. **Pick a configure preset** when CMake Tools asks: **Linux Debug** or **Windows Debug**. Only the presets for your OS are shown. If it doesn't ask, open the command palette (Ctrl+Shift+P) and run *CMake: Select Configure Preset*.
3. **Wait for the first configure.** It takes a few minutes because it downloads and builds SFML; progress shows in the Output panel. Until it finishes, the editor shows red squiggles under the SFML includes.

| Key | Action |
|---|---|
| **F7** | Build |
| **Ctrl+F5** | Run without debugger |
| **F5** | Debug. The first time, pick "Debug Commune (Linux, gdb)" or "(Windows, MSVC)" to match your OS |

To set a breakpoint, click left of a line number. A good first one is inside `Game::update` in `src/core/Game.cpp`.

The status bar at the bottom shows the active preset and has build, run and debug buttons. Switch to a **Release** preset for an optimized build.

---

## Building from the command line

**Linux**
```bash
cmake --preset linux-debug
cmake --build --preset linux-debug
cd build/linux-debug/bin && ./commune
```

**Windows.** Use the **Developer PowerShell for VS** from the Start menu, which puts `cl`, `cmake` and `ninja` on PATH:
```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
cd build\windows-debug\bin; .\commune.exe
```

Replace `debug` with `release` for an optimized build. Each preset builds into its own folder under `build/`, which git ignores.

---

## Moving between your Windows and Linux machines

- **Sync through GitHub.** Commit and `git push` before switching machines, and `git pull` when you sit down at the other one.
- **Line endings are handled for you.** `.gitattributes` stores text files with LF endings, so Windows and Linux checkouts don't produce diffs full of line-ending changes.
- **Build folders stay local.** `build/` is never committed, and each machine compiles its own copy of SFML once.
- **Write portable paths.** In code, use forward slashes (`"assets/textures/tiles.png"`), which work on both systems. Treat file names as case-sensitive: Windows doesn't care, but Linux does, so `Tiles.png` and `tiles.png` are different files there.
- **Check the Actions tab.** After every push, GitHub builds on both Windows and Linux, so if something compiles on one OS but not the other, you'll see it there. The Windows job also uploads a ready-to-run `commune-windows` zip.

---

## Project layout
```
src/
  main.cpp            entry point
  core/Game.*         window, fixed-timestep loop, camera, input
  world/World.*       tile grid, drawn as one vertex array
assets/
  textures/ fonts/ sounds/ data/    copied next to the executable on every build
.vscode/              shared editor, build and debug settings
.github/workflows/    CI builds for Windows and Linux
CMakeLists.txt        build definition (fetches SFML 3.1.0)
CMakePresets.json     Linux and Windows, Debug and Release configurations
```
The game runs with its own folder as the working directory, so asset paths like `"assets/fonts/ui.ttf"` resolve the same way from VS Code, Visual Studio or a terminal.

---

## Controls (prototype)
| Input | Action |
|---|---|
| WASD / arrows | Pan camera |
| Mouse wheel | Zoom |
| Left mouse (hold) | Paint tile |
| Right mouse (hold) | Erase to grass |
| 1 / 2 / 3 / 4 | Brush: Path / Garden / House / Water |
| Esc | Quit |

---

## Troubleshooting

**Windows: "cl is not a valid compiler" or "No CMAKE_CXX_COMPILER could be found."**
CMake can't see the MSVC compiler. Check that the "Desktop development with C++" workload is installed. Then either launch VS Code from the *Developer PowerShell for VS* by running `code .`, or run *CMake: Delete Cache and Reconfigure* from the command palette.

**Linux: "Could NOT find X11", "HarfBuzz" or similar.**
A system dependency from the Linux setup list is missing. Install it, then reconfigure.

**The game starts but can't load an asset.**
Make sure the file is in `assets/` and rebuild, because assets are copied on build. Paths are relative to the executable's folder.

**Anything else is weird.**
Run *CMake: Delete Cache and Reconfigure*, or delete the `build/` folder and configure again.
