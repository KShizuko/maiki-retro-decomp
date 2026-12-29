# Maiki Retro Client

A client for Eudemons Online that targets the game's alpha: the game, its engine and five content tools.

## Layout

- `maiki.sln` - the solution
- `src\MyShell` - the application, its dialogs and controls, the resources; `MyShell.exe`, which the game's folder calls `soul.exe`
- `src\3DRole`, `3DGameMap`, `3DBaseCode` - the roles and the messages, the map, the base code
- `src\C3_CORE_DLL`, `NDSound`, `DataModule` - the DLLs: the 3D engine on Direct3D 9, sound, the data files and packages
- `src\Shims` - the runtime's clock, start and number reading, for every program
- `src\3DSimpleObserver`, `Architect`, `DataCovert`, `Puzzle`, `TerrainEffectEditor` - the content tools
- `tests\` - a CppUnitTest project per module; `build_settings_tests` checks what every project's settings promise
- `props\` - the settings every project shares
- `distributable\` - the client's data that an installed 1025 does not have
- `assemble.ps1` - puts a playable client together from an installed 1025, `distributable\` and the built programs

## Requirements

- Visual Studio 2026 (version 18), Community or above, with "Desktop development with C++": MSVC v145, Windows SDK 10.0.26100 (Direct3D 9 and DirectSound come from it; no DirectX SDK is
  needed), C++ MFC for v145 (x86).

## Build

In a "Developer PowerShell for VS 2026", in this folder:

```powershell
msbuild maiki.sln /m /p:Configuration=Release /p:Platform=Win32
```

Everything lands in `bin\Release`. Only Win32 (x86) can be built.

## Tests

```powershell
vstest.console (Get-ChildItem bin\Release\*_tests.dll).FullName /Platform:x86
```

## Run

The client needs the game's data. Most of it comes from an installed client of patch 1025, which is not part of this copy; `distributable\` holds what this client needs besides, in the
client's own folders. In this folder, once the client is built:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File assemble.ps1 -Client1025 C:\Games\Eudemons1025 -Out C:\Games\MaikiRetro
```

(the two folders are examples). `assemble.ps1` puts a client together in the new folder: the data of the 1025 client, which it only reads, without its `ani` and `ini` folders, the files of
`distributable\` over it, and the programs built above. It checks that the 1025 client is the right one and that every file has arrived.

Start the game from a command prompt in the new folder, with the word the launcher gave it:

```
soul.exe blacknull
```

Without the word, or with a blank after it (PowerShell's `Start-Process` adds one), it says "Please run Play.exe first!" and quits.

`server.dat` is a list with one server, `MaikiRetro` at `127.0.0.1`. The client reaches it on port 9958, and the game on the address the AccountServer names, port 5816.

## Third-party code

The files that open with a copyright notice (Intel's JPEG library, Microsoft's DirectX samples) keep it.
