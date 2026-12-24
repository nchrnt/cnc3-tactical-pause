# Credits

## Code included

- [CNCStuff / cnc3_fps_patch](https://github.com/CNCStuff/cnc3_fps_patch/tree/4b8d499ce6a11a8d774ac77d967eb9b4a9a0512f) and its contributors provided the DirectInput proxy, game layout detection, FPS scheduler, timing corrections, configuration, logging, original build tools and implementation notes. Based on commit 4b8d499ce6a11a8d774ac77d967eb9b4a9a0512f. The original WTFPL v2 license is preserved in LICENSE.

## Changes in this distribution

This project adds the configurable tactical pause toggle for Tiberium Wars 1.10 and Kane's Wrath 1.3, session handling and the PAUSED overlay. The Windows packaging and CI workflow have been adapted for this distribution.

## Research and related projects

These projects were referenced during exploration. Their code is not bundled.

- [sp00nznet / tiberiumwars-recomp](https://github.com/sp00nznet/tiberiumwars-recomp) provided context on the Steam executable and engine research.
- [sp00nznet / pcrecomp](https://github.com/sp00nznet/pcrecomp) is the toolchain behind that recompilation project.
- [MetaIdea / cnc3-mod-60fps](https://github.com/MetaIdea/cnc3-mod-60fps) explored 60 FPS with normal gameplay speed.
- [MetaIdea / SageMetaTool](https://github.com/MetaIdea/SageMetaTool) is a related SAGE engine project.

The Windows package was built with [LLVM-MinGW](https://github.com/mstorsjo/llvm-mingw). No affiliation with or endorsement by these projects or Electronic Arts is implied.
