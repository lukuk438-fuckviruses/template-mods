# Ship Spin & Hitbox Bot (Geode mod)

## Build
1. Install the Geode SDK + CLI: https://docs.geode-sdk.org/getting-started/
2. Set `GEODE_SDK` to your SDK folder.
3. In this folder run:
   ```
   geode build
   ```
   The result is a `.geode` file in `build/` -- copy it to your GD `geode/mods` folder.

### No local setup? Use GitHub Actions
Push this folder to a GitHub repo. The workflow in `.github/workflows/build.yml`
builds the `.geode` for Windows/macOS/Android and uploads it as an artifact.

## Before publishing
Change `id` and `developer` in `mod.json` to your own.

## Files
- `src/PlayHook.cpp`   ship spin + hitbox bot (drawing & jump hints)
- `src/KeyHook.cpp`    "M" key toggle
- `src/PauseHook.cpp`  pause-menu button
- `src/SettingsPopup.hpp` the menu popup
- `src/Shared.hpp`     shared bot state
