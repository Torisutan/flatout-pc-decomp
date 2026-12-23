# flatout-pc-decomp

A work-in-progress decompilation of **FlatOut** for Windows (`flatout.exe` v1.1, Bugbear Entertainment, 2004, built with
Visual C++ .NET 2003 / DirectX 9): C++ source whose goal is byte-identical output from the original compiler, function by
function.

**This repository contains no files of the game.** You need your own legally obtained copy, plus the original toolchain,
to verify anything. Executables, game data, toolchains, SDKs and disassembly are deliberately excluded.

The project is at an early stage. The source does not link to a playable game.

## Layout

| Path | What |
|---|---|
| `src/`, `include/` | the reconstruction |
| `docs/ledger.json` | every written function: address, name, file, size, verdict |
| `docs/evidence/v11/` | tables made from the exe: function addresses, calls, recognised library functions, script function names |
| `tools/` | compile, link, compare, check the rules |

## Progress

*Generated from `docs/ledger.json`.*

Byte-identical: **15.76 %** of game code bytes `#####.........................`  
Byte-identical: **36.30 %** of game functions `###########...................`

| Stage | Functions | Code bytes |
|---|---:|---:|
| Byte-identical with the original | 1,318 (36.30 %) | 169,326 (15.76 %) |
| of these reviewed | 0 | 0 |
| Written, not yet byte-identical | 740 | 300,929 |
| Not yet written | 1,573 | 603,877 |
| **Game code total** | **3,631** | **1,074,132** |

Library code (C runtime, Lua, DirectX, FMOD, zlib) is excluded from the totals.

<details><summary>Per source file</summary>

| Source file | Functions byte-identical | Bytes byte-identical |
|---|---:|---:|
| `include/Car.h` | 1/1 | 100.0 % |
| `include/Font.h` | 1/2 | 35.8 % |
| `include/LuaTable.h` | 13/14 | 83.3 % |
| `include/Phrases.h` | 1/1 | 100.0 % |
| `include/Player.h` | 1/1 | 100.0 % |
| `include/Window.h` | 13/14 | 69.3 % |
| `src/AIDriver.cpp` | 12/21 | 39.6 % |
| `src/AILine.cpp` | 1/3 | 6.2 % |
| `src/AIManoeuvre.cpp` | 6/20 | 17.1 % |
| `src/ActiveNodes.cpp` | 1/6 | 5.8 % |
| `src/BaseLibrary.cpp` | 7/7 | 100.0 % |
| `src/Bfs.cpp` | 39/49 | 70.5 % |
| `src/Bzf.cpp` | 12/16 | 59.7 % |
| `src/Camera.cpp` | 31/53 | 40.3 % |
| `src/CameraEditor.cpp` | 12/31 | 18.7 % |
| `src/Car.cpp` | 6/17 | 26.7 % |
| `src/CarEquipment.cpp` | 6/14 | 19.4 % |
| `src/CarLid.cpp` | 1/2 | 15.3 % |
| `src/CarLights.cpp` | 3/4 | 27.5 % |
| `src/CarModel.cpp` | 0/1 | 0.0 % |
| `src/CarPerformance.cpp` | 3/9 | 12.4 % |
| `src/CollisionSound.cpp` | 5/8 | 27.3 % |
| `src/CommandLine.cpp` | 1/3 | 0.7 % |
| `src/ConfigRegistry.cpp` | 1/3 | 6.3 % |
| `src/Controller.cpp` | 38/44 | 64.6 % |
| `src/Credits.cpp` | 0/1 | 0.0 % |
| `src/DeviceTexture.cpp` | 0/1 | 0.0 % |
| `src/Drivetrain.cpp` | 3/4 | 73.2 % |
| `src/DynamicObject.cpp` | 10/25 | 26.7 % |
| `src/Encryption.cpp` | 1/1 | 100.0 % |
| `src/Engine.cpp` | 3/6 | 5.5 % |
| `src/EngineSound.cpp` | 0/9 | 0.0 % |
| `src/File.cpp` | 5/9 | 56.2 % |
| `src/Font.cpp` | 3/7 | 9.1 % |
| `src/FontManager.cpp` | 6/7 | 86.0 % |
| `src/ForceEffects.cpp` | 12/13 | 98.3 % |
| `src/ForceFeedback.cpp` | 11/25 | 37.0 % |
| `src/FullScreenImage.cpp` | 1/2 | 82.7 % |
| `src/GUI.cpp` | 41/63 | 33.1 % |
| `src/GameScript.cpp` | 51/63 | 52.8 % |
| `src/GameSpy.cpp` | 6/6 | 100.0 % |
| `src/Gearbox.cpp` | 3/6 | 15.7 % |
| `src/HighScores.cpp` | 0/1 | 0.0 % |
| `src/HingedObject.cpp` | 0/5 | 0.0 % |
| `src/IngameMenu.cpp` | 12/45 | 8.9 % |
| `src/InputHandler.cpp` | 5/6 | 49.8 % |
| `src/Inventory.cpp` | 9/14 | 18.4 % |
| `src/Joint.cpp` | 0/2 | 0.0 % |
| `src/JoystickController.cpp` | 25/36 | 63.5 % |
| `src/Joysticks.cpp` | 9/13 | 64.4 % |
| `src/LineBatch.cpp` | 5/6 | 92.7 % |
| `src/LinearSolver.cpp` | 0/5 | 0.0 % |
| `src/LoadingScreen.cpp` | 4/6 | 27.3 % |
| `src/LodSet.cpp` | 1/2 | 11.0 % |
| `src/LuaMath.cpp` | 2/2 | 100.0 % |
| `src/LuaObject.cpp` | 3/3 | 100.0 % |
| `src/LuaTable.cpp` | 15/21 | 56.4 % |
| `src/Material.cpp` | 1/2 | 32.8 % |
| `src/Memory.cpp` | 11/16 | 46.7 % |
| `src/Menu.cpp` | 23/36 | 36.0 % |
| `src/MenuCar.cpp` | 2/14 | 3.5 % |
| `src/MenuScene.cpp` | 20/29 | 38.0 % |
| `src/ModelBuffer.cpp` | 1/1 | 100.0 % |
| `src/Music.cpp` | 6/9 | 71.4 % |
| `src/Network.cpp` | 20/37 | 21.0 % |
| `src/NetworkConnection.cpp` | 11/14 | 69.1 % |
| `src/NetworkPlayer.cpp` | 5/8 | 44.6 % |
| `src/NetworkScoring.cpp` | 35/46 | 27.8 % |
| `src/NetworkScript.cpp` | 19/24 | 75.2 % |
| `src/NetworkTransport.cpp` | 8/11 | 49.1 % |
| `src/NodeSwitch.cpp` | 1/2 | 43.5 % |
| `src/NodeTree.cpp` | 2/3 | 43.5 % |
| `src/PackedVector.cpp` | 0/2 | 0.0 % |
| `src/PacketStatistics.cpp` | 1/2 | 57.1 % |
| `src/ParticleSystem.cpp` | 17/30 | 23.3 % |
| `src/Phrases.cpp` | 1/4 | 24.7 % |
| `src/Player.cpp` | 6/17 | 15.0 % |
| `src/PlayerHud.cpp` | 4/12 | 7.4 % |
| `src/PlayerProfile.cpp` | 62/65 | 95.6 % |
| `src/Race.cpp` | 8/19 | 7.1 % |
| `src/RaceLocal.cpp` | 1/2 | 50.1 % |
| `src/RaceLoop.cpp` | 2/5 | 13.7 % |
| `src/RaceMessages.cpp` | 13/23 | 28.4 % |
| `src/RaceScreens.cpp` | 10/15 | 50.9 % |
| `src/RaceViewport.cpp` | 2/2 | 100.0 % |
| `src/RadixSort.cpp` | 0/1 | 0.0 % |
| `src/Ragdoll.cpp` | 4/17 | 15.4 % |
| `src/Random.cpp` | 2/2 | 100.0 % |
| `src/RenderDevice.cpp` | 51/55 | 86.9 % |
| `src/Replay.cpp` | 2/4 | 20.7 % |
| `src/Samples.cpp` | 3/4 | 76.8 % |
| `src/SaveDevice.cpp` | 15/22 | 41.5 % |
| `src/SaveFlow.cpp` | 6/12 | 15.6 % |
| `src/SaveGame.cpp` | 6/7 | 64.5 % |
| `src/SaveScript.cpp` | 28/29 | 65.9 % |
| `src/Scoring.cpp` | 21/36 | 16.4 % |
| `src/ScriptError.cpp` | 2/2 | 100.0 % |
| `src/ScriptHost.cpp` | 7/9 | 51.0 % |
| `src/Segment.cpp` | 1/1 | 100.0 % |
| `src/Session.cpp` | 32/59 | 26.6 % |
| `src/SessionList.cpp` | 17/21 | 67.8 % |
| `src/SessionPlayer.cpp` | 17/25 | 61.8 % |
| `src/Settings.cpp` | 8/10 | 61.2 % |
| `src/Setup.cpp` | 9/13 | 56.1 % |
| `src/SkidMarks.cpp` | 1/3 | 28.5 % |
| `src/Sound.cpp` | 11/12 | 46.7 % |
| `src/SoundBank.cpp` | 2/6 | 8.0 % |
| `src/SoundFader.cpp` | 1/1 | 100.0 % |
| `src/Startup.cpp` | 10/16 | 30.8 % |
| `src/StateMachine.cpp` | 9/13 | 47.4 % |
| `src/Steering.cpp` | 5/6 | 40.7 % |
| `src/SurfaceSounds.cpp` | 2/3 | 23.8 % |
| `src/SystemLink.cpp` | 15/17 | 72.8 % |
| `src/Texture.cpp` | 10/11 | 87.8 % |
| `src/Timer.cpp` | 2/3 | 54.2 % |
| `src/Track.cpp` | 2/6 | 14.4 % |
| `src/TrackCameras.cpp` | 20/30 | 54.2 % |
| `src/TrackMap.cpp` | 0/1 | 0.0 % |
| `src/TrackObject.cpp` | 5/17 | 21.7 % |
| `src/TrackSection.cpp` | 2/5 | 27.1 % |
| `src/VectorMath.cpp` | 5/9 | 39.0 % |
| `src/VideoPlayer.cpp` | 18/30 | 33.6 % |
| `src/ViewVolume.cpp` | 0/1 | 0.0 % |
| `src/VirtualKeyboard.cpp` | 13/16 | 84.5 % |
| `src/VoiceManager.cpp` | 11/15 | 70.7 % |
| `src/Window.cpp` | 187/296 | 42.4 % |
| `src/WindowBorder.cpp` | 3/3 | 100.0 % |

</details>

## How it works

The original was compiled with link-time code generation (`/GL`, `/LTCG`): the linker generates the code, expands small
functions across files and picks argument registers for each function. A function can therefore only be compared inside a
linked image, and a change in one file can break a match in another. `tools/match.py` compiles everything, links it once and
compares every marked function with the original.

A function counts as byte-identical only when all its bytes agree **and** every address in it was checked: the right
function, variable, string, constant or DLL import. Functions with an unchecked address are not counted. The source has to be
plain 2004 C++ with real classes and members: no inline assembly, no hard-coded addresses, no raw offsets
(`tools/check_rules.py`). *Reviewed* functions also have no unknown members left.

There are no debug symbols for this game. The comment above each function says where its name comes from:

| Tag | Meaning |
|---|---|
| `script` | registered under that name for the game's Lua scripts |
| `string` | the name appears in a string in the exe |
| `sdk` | from the headers of the C runtime, STL, Lua, zlib, DirectX or FMOD |
| `community` | known from the modding community, re-checked against this exe |
| `inferred` | our own description of what the code does |

Most names, and the division into source files, are inferred.

## Building and verifying

Windows (or Wine) and Python 3.8 or later with `pip install capstone==5.0.7`. Put these in place (all of them are ignored by git):

| Path | What |
|---|---|
| `flatout.exe` | your copy of v1.1, SHA-1 `d52eab5eb7b0586a1b0a2cf1903504e4109edfda` |
| `toolchain/msvc710/Vc7/` | Visual C++ .NET 2003 without service pack: `bin` (compiler 13.10.3077), `include`, `lib`, `PlatformSDK` |
| `toolchain/dx_oct2004/sdk/` | the DirectX 9.0 SDK of October 2004: `Include`, `Lib` |
| `toolchain/src/lua-5.0.2/` | the source of Lua 5.0.2 |

    python tools/match.py               compile, link and compare everything
    python tools/match.py 0x004fb800    the same, with a listing of the differences in one function
    python tools/match.py --selftest    the matcher must reject wrong constants, members, imports and addresses
    python tools/check_rules.py         no inline asm, hard-coded addresses, raw offsets or untagged names
    python tools/layout.py              compare the member offsets of all classes with the comments

## Credits

[nya-common-fo1](https://github.com/gaycoderprincess/nya-common-fo1) by gaycoderprincess documents many structures and addresses of
the game. It is used as a reference; every name taken from it is marked `community`. No code was copied.

## License

All rights reserved. See `LICENSE`; for parts by others see `THIRD_PARTY.md`. FlatOut is a trademark of its respective holder. This project is not affiliated with or
endorsed by Bugbear Entertainment or the game's publishers.
