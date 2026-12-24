# C&C 3 Tactical Pause — Tiberium Wars & Kane's Wrath

## [⬇ Download v0.3.0 for Windows — one ZIP for both games](https://github.com/rocket-115/cnc3-tactical-pause/releases/download/v0.3.0/CNC3-Tactical-Pause-v0.3.0-Windows.zip)

**Steam on Windows · Offline single-player only**

Use the link above for the ready-to-play mod. GitHub's **Code → Download ZIP** contains source code.

Press **Space** to freeze the battle, select units and issue orders. Press it again to resume. A translucent **PAUSED** label appears at the top center. The included [CNCStuff FPS patch](https://github.com/CNCStuff/cnc3_fps_patch) targets 90 FPS while keeping the simulation at 15 Hz.

[Install](#install) · [Change the pause key](#change-the-pause-key) · [Known issues](#known-issues) · [Releases](https://github.com/rocket-115/cnc3-tactical-pause/releases)

## Install

1. Close the game and any standalone pause helper. Extract the Windows ZIP linked above.
2. In Steam, right-click your game and choose **Manage → Browse local files**. Find the folder below.
3. Back up any existing `dinput8.dll` and `fps_patch.ini` outside that folder. Other mods using this DLL name will conflict.
4. Copy **dinput8.dll** and **fps_patch.ini** beside the matching game file. If upgrading from v0.2.0, keep your INI to preserve your settings and replace only the DLL.
5. Launch through Steam and try Space in a skirmish. The DLL detects the game automatically.

| Steam game | Open this folder | Look for this file |
| --- | --- | --- |
| Tiberium Wars 1.10 | `RetailExe\1.10` | `cnc3game.dat` |
| Kane's Wrath 1.3 | `RetailExe\1.3` | `cnc3ep1.dat` |

For both games, repeat the installation in each folder. Each game has its own settings.

## Known issues

- **Kane's Wrath** crashed once when switching graphics to Ultra. The cause is unconfirmed. Pause and the FPS patch worked in a live test.
- Exclusive fullscreen may hide the label. Try windowed mode.
- The game may also respond to the original key binding. The hotkey may activate in menus or text fields. Resume before saving or leaving a mission.
- Campaign scripts and cutscenes have not been fully tested. Avoid multiplayer because the mod may cause desyncs. There is no automatic multiplayer lockout.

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
The mod checks the image size, timestamp, pause command and logic check at runtime. The second supported executable is Steam Kane's Wrath 1.3 (SHA-256 1716C954AB80CF05752F4A4A467D34313A95A55A408718270F96382E330572F3). Other builds are unsupported. The FPS patch has its own layout checks.

The session hook in `src/runtime.c` arms hotkey detection in `src/game_patches.c`. The mod uses the engine's logic pause flag and leaves order handling to the game. The click-through label lives in `src/badge.h`. See `docs/implementation.md` for upstream timing details.

## Credits and license

Based on **CNCStuff/cnc3_fps_patch**. Thanks to **sp00nznet** for Tiberium Wars recompilation research and **MetaIdea** for earlier SAGE modding work. See CREDITS.md for project links and code provenance.

Distributed under the WTFPL v2 in LICENSE. This unofficial project contains no EA game files. You need your own copy of the game. Game names and trademarks belong to their respective owners.
