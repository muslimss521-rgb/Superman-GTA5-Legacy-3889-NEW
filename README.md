# Superman GTA 5 Legacy

A clean C++17 ScriptHookV ASI mod for Grand Theft Auto V.

## Development principles
- Native C++ implementation; no script-based gameplay layer.
- Feature modules are isolated behind small interfaces.
- Configuration is loaded from `Superman.ini`.
- Game natives are accessed only through the ScriptHookV SDK adapter.
- Every feature must be independently toggleable and safe to shut down.

## Build
1. Install Visual Studio 2022 with the Desktop development with C++ workload.
2. Obtain the official ScriptHookV SDK and set `SCRIPHOOKV_SDK_DIR` to its SDK directory.
3. Configure with CMake for x64:
   ```powershell
   cmake -S . -B build -A x64 -DSCRIPHOOKV_SDK_DIR="C:/SDK/ScriptHookV"
   cmake --build build --config Release
   ```
4. Copy the resulting `Superman.asi` and `Superman.ini` beside GTA5.exe.

This repository contains source code only. Game files and third-party SDK binaries are not included.

## Custom flight animations

The build artifact includes these YCD files:
- `gtaxdev@hover_anim.ycd` — hover dictionary / `hover_anim` clip.
- `gtaxdev@boost_anim.ycd` — boost dictionary / `boost_anim` clip.
- `gtaxdev@superboost_anim.ycd` — superboost dictionary / `superboost_anim` clip.

**Important:** placing the YCD files beside `Superman.asi` or in an ordinary `anims` folder does not register them with GTA V's streaming system. They must be installed as streamed animation resources in a valid GTA V DLC pack (for example, under the DLC pack's `x64/anim/stream` location, with the pack registered in `dlclist.xml`). Until the dictionaries are registered and loaded by the game, `REQUEST_ANIM_DICT` cannot play these custom clips. The CI artifact currently bundles the YCD files; it does not build or install a DLC pack.

## Initial architecture
- `core`: plugin lifecycle, update loop, module registry and logging.
- `config`: INI settings and defaults.
- `flight`: H toggles flight; W/S move forward/backward and A/D strafe relative to the gameplay camera. W+Shift selects Boost; double-tap Shift while holding W selects Superboost.
- Releasing all movement keys returns to Hover; gravity remains disabled while flight is active.
- `animation`: animation state coordination.
- `combat`: damage and impact logic.
- `lasers`: heat-vision targeting and damage.
- `powers`: super abilities and shockwaves.
- `audio`: sound event routing.
- `ui`: HUD and input hints.
- `game`: isolated ScriptHookV/native adapter.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).
