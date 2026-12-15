# DGDmenu (Geode mod)

Targets **Geode 6.0.0** and **Geometry Dash 2.2091**. Needs Geode CLI 4.0.0+ and a C++23 compiler.

## Features
- Floating button on every screen: tap = open menu, drag = move. Size is adjustable in the Menu tab.
  By default it hides while you are inside a level (it still shows in the pause menu and end screen).
- **Player:** Speedhack, Noclip
- **Visual:** Show Hitboxes, No Death Effect, Status Overlay
- **Fun:** Jumpscare, Separate Dual Icons (cogwheel = options)
- **Menu:** Safe Mode, Hide Button In Levels, Button Size, Custom Button Image (pick a PNG or JPG), Reset Position

## Jumpscare
Plays a full-screen image and sound when you die (off by default, it is loud!).
Options: chance, volume, length, image, sound, screen shake, Test button.
Custom files: put these in the mod's config folder (`geode/config/damarling.dgdmenu/`) and pick "Custom" in the options:
- `jumpscare.png`
- `jumpscare_sound.ogg` (or `.mp3` / `.wav`)

## Separate Dual Icons
Choose player 2's icon for every game mode, plus optional custom colours and glow.
Takes effect when a level starts. Only affects play mode, not the editor.

## Build
1. Install the Geode CLI and SDK: https://docs.geode-sdk.org/getting-started/
2. `geode build`, then copy the `.geode` into `Geometry Dash/geode/mods`.
Or push to GitHub and use the "Build Geode Mod" workflow.

## Notes
- Safe Mode is on by default so cheated attempts aren't saved. Don't submit cheated runs to leaderboards.
- Speedhack doesn't change music pitch. No keybind yet.
- The jumpscare images and sound are generated placeholders. Replace the files in `resources/` to change them.
