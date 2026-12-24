# Tactical Pause | Tiberium Wars and Kane's Wrath (preview)

Windows Steam editions only. Offline single-player only.

## [⬇ Download the Windows ZIP (v0.2.0)](https://github.com/rocket-115/cnc3-tactical-pause/releases/download/v0.2.0/TW-Tactical-Pause-v0.2.0-Windows.zip)

**Steam Tiberium Wars 1.10 · Offline single-player**  
The ZIP includes the ready-to-use mod. GitHub’s green **Code → Download ZIP** button downloads the source code.

[Installation instructions](#install) · [All releases](https://github.com/rocket-115/cnc3-tactical-pause/releases)

Plan orders while the battlefield is frozen. Press **Space** (default) again to resume. A small, translucent **PAUSED** label appears at the top center. The same DLL includes the [CNCStuff FPS patch](https://github.com/CNCStuff/cnc3_fps_patch), configured for 90 FPS with a 15 Hz simulation.

**Supported builds: Tiberium Wars 1.10 and Kane's Wrath 1.3**

## Install

1. Close the game and any standalone tactical pause helper. Use the preview ZIP. The public v0.2.0 release supports Tiberium Wars only.
2. In Steam, right-click your game and choose Manage > Browse local files. For Tiberium Wars open `RetailExe\1.10` (cnc3game.dat). For Kane's Wrath open `RetailExe\1.3` (cnc3ep1.dat).
3. Back up any existing `dinput8.dll` and `fps_patch.ini` outside the game directory. Other mods using this DLL name cannot be installed alongside this build.
4. Extract **dinput8.dll** and **fps_patch.ini** beside the matching .dat file. Launch through Steam as usual.

## Play

Start a skirmish. Press Space, select units, give orders, then press Space again to execute them. The game may also respond to its original binding for the chosen key. The mod polls the configured key while the game is focused, including during some menus or text entry. Resume before saving or leaving a mission.

The integrated toggle has been observed in Tiberium Wars. Kane's Wrath has passed simulated tests only. The label passed a simulated window test. Exclusive fullscreen may hide it, so try windowed mode. Campaign scripts and cutscenes have not been verified. Avoid multiplayer, where this mod may cause desyncs. There is no automatic multiplayer lockout.

## Change the pause key

Close the game. Edit the existing setting in `fps_patch.ini` beside the matching .dat file. If upgrading from v0.1.0, replace the DLL and append this section to your existing INI.

```ini
[tactical_pause]
pause_key=SPACE
```

Replace `SPACE` with a key such as `P`, `F6` or `CTRL+SPACE`. Save and restart the game. Names are case-insensitive. Missing or invalid settings fall back to Space.

Supported keys are A-Z, 0-9, F1-F24, SPACE, TAB, BACKSPACE, ENTER, PAUSE, INSERT, DELETE, HOME, END, PAGEUP and PAGEDOWN. Optional modifiers are CTRL, SHIFT and ALT. Hold the listed modifiers before pressing the key. Extra modifiers prevent a toggle. Choose a shortcut that does not conflict with Windows or the game.

## Settings and removal

With the game closed, set `target_fps` in `fps_patch.ini` to 45, 60, 75 or 90. Restart after editing. The target is a cap, and actual frame rates depend on your system. Setting `enabled=0` disables the integrated hooks, including pause. Check `fps_patch.log` for the applied rate and pause toggles.

To uninstall, close the game, remove the two installed files and restore your backups. The generated log can also be removed.

## Build from source

Use LLVM-MinGW with its bin directory on PATH. In PowerShell at the repository root run:

```powershell
./build.ps1
```

The script creates a distributable archive in `dist`. GitHub Actions builds a Windows artifact on push or pull request without publishing releases.

## Compatibility and development

The Tiberium Wars pause logic targets the original Steam 1.10 executable with SHA-256
`AF568A89B6D0D4F69EC690CF1D443539CB15AFE197B96AC3FC5BF0EC0A56D141`.
The mod checks the image size, timestamp, pause command and logic check at runtime. Steam Kane's Wrath 1.3 is experimental (SHA-256 1716C954AB80CF05752F4A4A467D34313A95A55A408718270F96382E330572F3). Other builds are unsupported. The FPS patch has its own layout checks.

The session hook in `src/runtime.c` arms hotkey detection in `src/game_patches.c`. The mod uses the engine's logic pause flag and leaves order handling to the game. The click-through label lives in `src/badge.h`. See `docs/implementation.md` for upstream timing details.

## Credits and license

Based on **CNCStuff/cnc3_fps_patch**. Thanks to **sp00nznet** for Tiberium Wars recompilation research and **MetaIdea** for earlier SAGE modding work. See CREDITS.md for project links and code provenance.

Distributed under the WTFPL v2 in LICENSE. This unofficial project contains no EA game files. You need your own copy of the game. Game names and trademarks belong to their respective owners.
