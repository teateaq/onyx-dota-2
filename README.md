# Dota 2 Training Overlay (offline demo)

A standalone C++17 + Dear ImGui desktop app containing:
- ESP-style practice markers backed by synthetic sample data.
- Dodge timing trainer (manual reaction-time exercise).
- Fictional minimap for map-awareness practice.
- Manual last-hit timing calculator.

## Important limits
This project does **not** connect to Dota 2. It does not read game memory, inspect packets,
hook or inject into the game, reveal fog-of-war, automate inputs, or modify game files.
The labels are training/demo features, not a working cheat.

## Build
Requirements: CMake 3.20+, a C++17 compiler, Git, GLFW build dependencies, and OpenGL.

```bash
cmake -S . -B build
cmake --build build --config Release
```

CMake downloads GLFW and Dear ImGui from their upstream repositories during configuration,
so an internet connection is needed for the first build.

Run the produced `dota2_training_overlay` executable (on Windows, in `build/Release/` for
multi-config generators).

## Controls
Use the mouse to switch tabs and adjust sliders. Close the window to exit.


## Build a Windows .exe with GitHub Actions

1. Create a GitHub repository and upload/push the contents of this folder.
2. Open the repository's **Actions** tab.
3. Select **Build Windows EXE** and click **Run workflow** (or push to `main`/`master`).
4. Open the completed workflow run and download the artifact named
   `Dota2-Training-Overlay-Windows-x64` from the Artifacts section.
5. Extract the downloaded ZIP to get `dota2_training_overlay.exe`.

The workflow builds a Windows x64 Release executable on GitHub's Windows runner.
