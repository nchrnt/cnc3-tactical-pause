$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force dist | Out-Null
    $sources = (Get-ChildItem src/*.c).FullName
    & i686-w64-mingw32-clang.exe -std=c11 -O2 -DNDEBUG -Isrc -shared $sources src/dinput8.def -lkernel32 -lwinmm -luser32 -lgdi32 -o dist/dinput8.dll
    if ($LASTEXITCODE -ne 0) { throw 'Compilation failed' }
    & i686-w64-mingw32-clang.exe -std=c11 -Isrc tests/config.c src/config.c -o dist/config-test.exe
    if ($LASTEXITCODE -ne 0) { throw 'Test compilation failed' }
    & ./dist/config-test.exe
    if ($LASTEXITCODE -ne 0) { throw 'INI tests failed' }
    Copy-Item fps_patch.ini.example dist/fps_patch.ini
    Compress-Archive -Path dist/dinput8.dll,dist/fps_patch.ini,README.md,CREDITS.md,LICENSE -DestinationPath dist/CNC3-Tactical-Pause-Windows.zip -Force
} finally { Pop-Location }
