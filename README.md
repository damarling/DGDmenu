# Hack Menu (Geode mod)

Targets **Geode 6.0.0** and **Geometry Dash 2.2091** (the 2.209x line). Requires the Geode CLI 4.0.0 or newer and a C++23 compiler.
Before building, change `id` and `developer` in `mod.json`.

## Features
- Floating button on every screen: tap = open menu, drag = move (position is saved)
- Speedhack (0.05x–10x), Noclip (+hit counter), Show Hitboxes, No Death Effect
- Status overlay, Safe Mode (blocks saving/completing runs that used cheats)

## Build option A: locally
1. Install the Geode CLI and SDK: https://docs.geode-sdk.org/getting-started/
2. Make sure the SDK is v6 (`geode sdk update`), and `GEODE_SDK` is set.
3. In this folder: `geode build`
4. Copy the produced `.geode` into `Geometry Dash/geode/mods`.

## Build option B: GitHub Actions
Push this folder to a GitHub repo, run the "Build Geode Mod" workflow, and download the `.geode` from the artifacts.

## Notes
- Geode 6 removed `Popup<>` templates and rewrote `TextInput`; the menu code already uses the new APIs.
- The floating button lives in `OverlayManager` and is re-added on `TexturesLoaded`, as the v6 docs require.
- 2.209 changed parts of the pause menu, so the old pause-screen button was dropped in favour of the floating one.
- Game hooks (`PlayLayer`, `PlayerObject`, `GJGameLevel`) use the 2.2081-era signatures. If the compiler reports a mismatch, check the Geode bindings for 2.2091 and adjust.
- Safe Mode is on by default so cheated attempts aren't saved. Don't submit cheated runs to leaderboards.
- Speedhack doesn't change music pitch. No keybind yet (v6 reworked keybinds).
