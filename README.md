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

Byte-identical: **19.13 %** of game code bytes `######........................`  
Byte-identical: **41.46 %** of game functions `############..................`

| Stage | Functions | Code bytes |
|---|---:|---:|
| Byte-identical with the original | 1,502 (41.46 %) | 205,443 (19.13 %) |
| of these reviewed | 0 | 0 |
| Written, not yet byte-identical | 748 | 319,970 |
| Not yet written | 1,373 | 548,252 |
| **Game code total** | **3,623** | **1,073,665** |

Library code (C runtime, Lua, DirectX, FMOD, zlib, unchanged functions of the Open Dynamics Engine) is excluded from the totals.

### Physics: Open Dynamics Engine

Parts of the game's physics come from the [Open Dynamics Engine](https://www.ode.org/) 0.5 of May 2004. Its source was compiled and linked like the
game and compared with it. *Byte-identical* functions are unchanged library code. *Similar* is only a hint from the order of instructions, not a proof:
Bugbear changed much of this code.

| Address | Closest ODE function | Result |
|---|---|---|
| `0x004ac860` | `getHingeAngleFromRelativeQuat` (`joint.cpp`) | similar |
| `0x004acd80` | `dQMultiply1` (`rotation.cpp`) | similar |
| `0x004ae4b0` | `intersectRectQuad` (`collision_std.cpp`) | byte-identical |
| `0x004ae690` | `cullPoints` (`collision_std.cpp`) | similar |
| `0x004aea90` | `dBoxBox` (`collision_std.cpp`) | similar |
| `0x004b4ce0` | `testRotationalLimit` (`joint.cpp`) | similar |
| `0x004b5740` | `MultiplyAdd2_sym_p8p` (`stepfast.cpp`) | similar |
| `0x004b7060` | `transfer_i_from_C_to_N` (`lcp.cpp`) | similar |
| `0x00502830` | `dPlaneSpace` (`odemath.cpp`) | similar |
| `0x005028f0` | `dLDLTAddTL` (`matrix.cpp`) | similar |

<details><summary>Per source file</summary>

| Source file | Functions byte-identical | Bytes byte-identical |
|---|---:|---:|
| `include/Camera.h` | 6/6 | 100.0 % |
| `include/Car.h` | 1/1 | 100.0 % |
| `include/Font.h` | 1/2 | 35.8 % |
| `include/LuaTable.h` | 13/14 | 83.3 % |
| `include/Phrases.h` | 1/1 | 100.0 % |
| `include/Player.h` | 1/1 | 100.0 % |
| `include/Window.h` | 13/14 | 69.3 % |
| `src/AIDriver.cpp` | 13/21 | 44.4 % |
| `src/AILine.cpp` | 1/3 | 6.2 % |
| `src/AIManoeuvre.cpp` | 8/20 | 21.7 % |
| `src/ActiveNodes.cpp` | 4/13 | 9.2 % |
| `src/BaseLibrary.cpp` | 7/7 | 100.0 % |
| `src/Bfs.cpp` | 42/49 | 78.4 % |
| `src/Bzf.cpp` | 12/16 | 59.7 % |
| `src/Camera.cpp` | 44/53 | 74.8 % |
| `src/CameraEditor.cpp` | 13/31 | 24.5 % |
| `src/Car.cpp` | 6/22 | 17.3 % |
| `src/CarEquipment.cpp` | 6/14 | 19.4 % |
| `src/CarLid.cpp` | 1/2 | 15.3 % |
| `src/CarLights.cpp` | 3/4 | 27.5 % |
| `src/CarModel.cpp` | 0/1 | 0.0 % |
| `src/CarPerformance.cpp` | 3/9 | 12.4 % |
| `src/CollisionSound.cpp` | 6/8 | 32.9 % |
| `src/CollisionSpace.cpp` | 5/17 | 6.1 % |
| `src/CommandLine.cpp` | 1/3 | 0.7 % |
| `src/ConfigRegistry.cpp` | 1/3 | 6.3 % |
| `src/Contacts.cpp` | 1/4 | 27.0 % |
| `src/Controller.cpp` | 39/44 | 68.9 % |
| `src/Credits.cpp` | 0/1 | 0.0 % |
| `src/DeviceBuffers.cpp` | 10/12 | 78.2 % |
| `src/DeviceTexture.cpp` | 12/22 | 36.6 % |
| `src/DisplayModes.cpp` | 1/3 | 6.7 % |
| `src/Drivetrain.cpp` | 3/4 | 73.2 % |
| `src/DynamicObject.cpp` | 15/32 | 31.3 % |
| `src/Encryption.cpp` | 1/1 | 100.0 % |
| `src/Engine.cpp` | 3/6 | 5.5 % |
| `src/EngineSound.cpp` | 2/9 | 3.5 % |
| `src/File.cpp` | 7/9 | 70.4 % |
| `src/Flares.cpp` | 0/1 | 0.0 % |
| `src/Font.cpp` | 3/7 | 9.1 % |
| `src/FontManager.cpp` | 6/7 | 86.0 % |
| `src/ForceEffects.cpp` | 12/13 | 98.3 % |
| `src/ForceFeedback.cpp` | 11/25 | 37.0 % |
| `src/FullScreenImage.cpp` | 2/2 | 100.0 % |
| `src/GUI.cpp` | 51/68 | 45.3 % |
| `src/Game.cpp` | 13/16 | 49.3 % |
| `src/GameScript.cpp` | 45/47 | 94.8 % |
| `src/GameSpy.cpp` | 6/6 | 100.0 % |
| `src/Gearbox.cpp` | 3/6 | 15.7 % |
| `src/HighScores.cpp` | 0/1 | 0.0 % |
| `src/HingedObject.cpp` | 0/5 | 0.0 % |
| `src/IngameMenu.cpp` | 13/45 | 10.0 % |
| `src/InputHandler.cpp` | 6/6 | 100.0 % |
| `src/Inventory.cpp` | 9/14 | 18.4 % |
| `src/Joint.cpp` | 2/6 | 18.7 % |
| `src/JoystickController.cpp` | 26/36 | 65.1 % |
| `src/Joysticks.cpp` | 9/13 | 64.4 % |
| `src/Light.cpp` | 2/3 | 62.4 % |
| `src/LineBatch.cpp` | 7/7 | 100.0 % |
| `src/LinearSolver.cpp` | 0/5 | 0.0 % |
| `src/LoadingScreen.cpp` | 4/6 | 27.3 % |
| `src/LodSet.cpp` | 1/2 | 11.0 % |
| `src/LuaMath.cpp` | 2/2 | 100.0 % |
| `src/LuaObject.cpp` | 3/3 | 100.0 % |
| `src/LuaTable.cpp` | 15/21 | 56.4 % |
| `src/Material.cpp` | 1/2 | 32.8 % |
| `src/Memory.cpp` | 11/16 | 46.7 % |
| `src/Menu.cpp` | 28/36 | 46.7 % |
| `src/MenuCar.cpp` | 3/14 | 9.2 % |
| `src/MenuScene.cpp` | 23/29 | 51.3 % |
| `src/ModelBuffer.cpp` | 1/1 | 100.0 % |
| `src/ModelFile.cpp` | 2/3 | 46.4 % |
| `src/Music.cpp` | 6/9 | 71.4 % |
| `src/Network.cpp` | 20/37 | 21.0 % |
| `src/NetworkConnection.cpp` | 13/14 | 82.6 % |
| `src/NetworkPlayer.cpp` | 8/13 | 46.5 % |
| `src/NetworkRace.cpp` | 9/14 | 44.9 % |
| `src/NetworkScoring.cpp` | 37/46 | 39.7 % |
| `src/NetworkScript.cpp` | 20/24 | 79.1 % |
| `src/NetworkTransport.cpp` | 8/11 | 49.1 % |
| `src/NodeSwitch.cpp` | 1/2 | 43.5 % |
| `src/NodeTree.cpp` | 2/3 | 43.5 % |
| `src/ObjectParts.cpp` | 7/12 | 29.6 % |
| `src/PackedVector.cpp` | 0/2 | 0.0 % |
| `src/PacketStatistics.cpp` | 1/2 | 57.1 % |
| `src/ParticleSystem.cpp` | 21/39 | 20.2 % |
| `src/Phrases.cpp` | 1/4 | 24.7 % |
| `src/Player.cpp` | 6/18 | 14.5 % |
| `src/PlayerHud.cpp` | 4/12 | 7.4 % |
| `src/PlayerProfile.cpp` | 62/65 | 95.6 % |
| `src/Race.cpp` | 8/19 | 7.1 % |
| `src/RaceLocal.cpp` | 2/2 | 100.0 % |
| `src/RaceLoop.cpp` | 3/6 | 17.7 % |
| `src/RaceMessages.cpp` | 13/23 | 28.4 % |
| `src/RaceScreens.cpp` | 10/15 | 50.9 % |
| `src/RaceViewport.cpp` | 2/2 | 100.0 % |
| `src/RadixSort.cpp` | 0/1 | 0.0 % |
| `src/Ragdoll.cpp` | 6/24 | 13.6 % |
| `src/Random.cpp` | 2/2 | 100.0 % |
| `src/RenderDevice.cpp` | 57/65 | 78.9 % |
| `src/Replay.cpp` | 2/4 | 20.7 % |
| `src/Samples.cpp` | 4/4 | 100.0 % |
| `src/SaveDevice.cpp` | 17/22 | 54.5 % |
| `src/SaveFlow.cpp` | 6/12 | 15.6 % |
| `src/SaveGame.cpp` | 6/7 | 64.5 % |
| `src/SaveScript.cpp` | 29/29 | 100.0 % |
| `src/Scene.cpp` | 2/6 | 29.4 % |
| `src/SceneRenderer.cpp` | 2/4 | 49.8 % |
| `src/Scoring.cpp` | 21/36 | 16.4 % |
| `src/ScriptError.cpp` | 2/2 | 100.0 % |
| `src/ScriptHost.cpp` | 7/9 | 51.0 % |
| `src/SectorTree.cpp` | 0/3 | 0.0 % |
| `src/Segment.cpp` | 1/1 | 100.0 % |
| `src/Session.cpp` | 32/59 | 26.6 % |
| `src/SessionList.cpp` | 17/21 | 67.8 % |
| `src/SessionPlayer.cpp` | 19/25 | 66.1 % |
| `src/Settings.cpp` | 8/10 | 61.2 % |
| `src/Setup.cpp` | 10/13 | 63.8 % |
| `src/SkidMarks.cpp` | 1/3 | 28.5 % |
| `src/SkyDome.cpp` | 2/2 | 100.0 % |
| `src/Sound.cpp` | 11/12 | 46.7 % |
| `src/SoundBank.cpp` | 4/6 | 59.9 % |
| `src/SoundFader.cpp` | 1/1 | 100.0 % |
| `src/Startup.cpp` | 10/16 | 30.8 % |
| `src/StateMachine.cpp` | 9/13 | 47.4 % |
| `src/Steering.cpp` | 5/7 | 22.3 % |
| `src/SurfaceSounds.cpp` | 3/4 | 39.5 % |
| `src/SystemLink.cpp` | 15/17 | 72.8 % |
| `src/Texture.cpp` | 10/11 | 87.8 % |
| `src/Timer.cpp` | 2/3 | 54.2 % |
| `src/Track.cpp` | 4/8 | 25.9 % |
| `src/TrackCameras.cpp` | 21/30 | 58.3 % |
| `src/TrackCollision.cpp` | 3/5 | 7.3 % |
| `src/TrackMap.cpp` | 0/5 | 0.0 % |
| `src/TrackObject.cpp` | 7/19 | 22.1 % |
| `src/TrackSection.cpp` | 2/5 | 27.1 % |
| `src/VectorMath.cpp` | 5/9 | 39.0 % |
| `src/VideoPlayer.cpp` | 20/30 | 42.7 % |
| `src/ViewVolume.cpp` | 0/2 | 0.0 % |
| `src/VirtualKeyboard.cpp` | 13/16 | 84.5 % |
| `src/VoiceManager.cpp` | 11/15 | 70.7 % |
| `src/Water.cpp` | 1/2 | 26.7 % |
| `src/Window.cpp` | 199/297 | 48.9 % |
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
| `sdk` | from the headers of the C runtime, STL, Lua, zlib, DirectX or FMOD, or from the Open Dynamics Engine |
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
| `toolchain/src/ode-0.5/` | only for `tools/odemap.py`: the source of the Open Dynamics Engine 0.5 |

    python tools/match.py               compile, link and compare everything
    python tools/match.py 0x004fb800    the same, with a listing of the differences in one function
    python tools/match.py --selftest    the matcher must reject wrong constants, members, imports and addresses
    python tools/check_rules.py         no inline asm, hard-coded addresses, raw offsets or untagged names
    python tools/odemap.py 0x004ae690   the closest functions of the Open Dynamics Engine
    python tools/layout.py              compare the member offsets of all classes with the comments

## Credits

[nya-common-fo1](https://github.com/gaycoderprincess/nya-common-fo1) by gaycoderprincess documents many structures and addresses of
the game. It is used as a reference; every name taken from it is marked `community`. No code was copied.

The [Open Dynamics Engine](https://www.ode.org/) by Russell L. Smith is where parts of the game's physics come from. Functions reconstructed with the help of
its source say so in an `origin` comment.

## License

All rights reserved. See `LICENSE`; for parts by others see `THIRD_PARTY.md`. FlatOut is a trademark of its respective holder. This project is not affiliated with or
endorsed by Bugbear Entertainment or the game's publishers.
