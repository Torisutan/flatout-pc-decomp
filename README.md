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
| `docs/instances.json` | functions made from templates or by the compiler, with verdict |
| `docs/evidence/v11/` | tables made from the exe: function addresses, calls, recognised library functions, script function names |
| `tools/` | compile, link, compare, check the rules |

## Progress

*Generated from `docs/ledger.json` and `docs/instances.json`.*

Byte-identical: **25.81 %** of game code bytes `########......................`  
Byte-identical: **54.70 %** of game functions `################..............`

| Stage | Functions | Code bytes |
|---|---:|---:|
| Byte-identical with the original | 1,816 (54.70 %) | 269,422 (25.81 %) |
| of these reviewed | 0 | 0 |
| Written, not yet byte-identical | 715 | 369,965 |
| Not yet written | 789 | 404,549 |
| **Game code total** | **3,320** | **1,043,936** |

Library code (C runtime, Lua, DirectX, FMOD, zlib, STL, unchanged functions of the Open Dynamics Engine) is excluded from the totals.

Functions that nobody wrote are excluded as well once they are proved identical: 135 made by the compiler (deleting destructors, implicit constructors and the like) and 145 from
templates of the C++ library. They are compared too, but are no progress. The total therefore shrinks a little as more of them are found.
Functions made from templates of the game itself count (79 so far, row `templates` below). *This way of counting is new since 23 December 2026: it raised the figure by about*
*six percentage points of functions without new code.*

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
| `include/Shader.h` | 4/4 | 100.0 % |
| `include/Window.h` | 13/14 | 69.3 % |
| `src/AIDriver.cpp` | 13/21 | 44.4 % |
| `src/AILine.cpp` | 1/3 | 6.2 % |
| `src/AIManoeuvre.cpp` | 8/20 | 21.7 % |
| `src/ActiveNodes.cpp` | 4/13 | 9.2 % |
| `src/BaseLibrary.cpp` | 7/7 | 100.0 % |
| `src/Bfs.cpp` | 42/49 | 78.4 % |
| `src/BodyRecord.cpp` | 1/3 | 1.6 % |
| `src/BoxBox.cpp` | 0/1 | 0.0 % |
| `src/BoxCuller.cpp` | 1/1 | 100.0 % |
| `src/Bzf.cpp` | 12/16 | 59.7 % |
| `src/Camera.cpp` | 48/60 | 55.7 % |
| `src/CameraEditor.cpp` | 31/34 | 76.4 % |
| `src/Car.cpp` | 8/31 | 14.9 % |
| `src/CarEquipment.cpp` | 6/14 | 19.4 % |
| `src/CarLid.cpp` | 1/2 | 15.3 % |
| `src/CarLights.cpp` | 3/4 | 27.5 % |
| `src/CarModel.cpp` | 0/1 | 0.0 % |
| `src/CarPerformance.cpp` | 3/9 | 12.4 % |
| `src/CarShadow.cpp` | 9/10 | 97.1 % |
| `src/CarWorld.cpp` | 0/2 | 0.0 % |
| `src/CollisionQuery.cpp` | 1/7 | 15.3 % |
| `src/CollisionSound.cpp` | 6/8 | 32.9 % |
| `src/CollisionSpace.cpp` | 5/17 | 6.1 % |
| `src/CommandLine.cpp` | 1/3 | 0.7 % |
| `src/ConfigRegistry.cpp` | 2/3 | 17.8 % |
| `src/Contacts.cpp` | 1/4 | 27.0 % |
| `src/Controller.cpp` | 42/46 | 77.1 % |
| `src/Credits.cpp` | 0/1 | 0.0 % |
| `src/DeviceBuffers.cpp` | 10/12 | 78.2 % |
| `src/DeviceTexture.cpp` | 15/25 | 56.5 % |
| `src/DisplayModes.cpp` | 1/3 | 6.7 % |
| `src/Drivetrain.cpp` | 3/4 | 73.2 % |
| `src/DynamicObject.cpp` | 16/35 | 30.0 % |
| `src/Encryption.cpp` | 1/1 | 100.0 % |
| `src/Engine.cpp` | 3/6 | 5.5 % |
| `src/EngineSound.cpp` | 2/9 | 3.5 % |
| `src/File.cpp` | 7/9 | 70.4 % |
| `src/Flares.cpp` | 0/2 | 0.0 % |
| `src/Font.cpp` | 10/12 | 49.2 % |
| `src/FontManager.cpp` | 7/7 | 100.0 % |
| `src/ForceEffects.cpp` | 12/13 | 98.3 % |
| `src/ForceFeedback.cpp` | 11/25 | 37.0 % |
| `src/FullScreenImage.cpp` | 2/4 | 11.7 % |
| `src/GUI.cpp` | 54/68 | 49.0 % |
| `src/Game.cpp` | 13/18 | 46.0 % |
| `src/GameScript.cpp` | 45/47 | 94.8 % |
| `src/GameSpy.cpp` | 6/6 | 100.0 % |
| `src/Gearbox.cpp` | 3/7 | 13.0 % |
| `src/HighScores.cpp` | 0/1 | 0.0 % |
| `src/HingedObject.cpp` | 0/5 | 0.0 % |
| `src/Image.cpp` | 5/8 | 39.2 % |
| `src/IngameMap.cpp` | 1/2 | 7.9 % |
| `src/IngameMenu.cpp` | 14/45 | 10.6 % |
| `src/InputHandler.cpp` | 6/6 | 100.0 % |
| `src/Inventory.cpp` | 9/14 | 18.4 % |
| `src/Joint.cpp` | 3/8 | 15.7 % |
| `src/JoystickController.cpp` | 26/36 | 65.1 % |
| `src/Joysticks.cpp` | 10/13 | 75.6 % |
| `src/LcpSolver.cpp` | 0/4 | 0.0 % |
| `src/Light.cpp` | 8/15 | 26.2 % |
| `src/LineBatch.cpp` | 7/7 | 100.0 % |
| `src/LinearSolver.cpp` | 0/6 | 0.0 % |
| `src/LoadingScreen.cpp` | 5/6 | 58.3 % |
| `src/LodSet.cpp` | 2/2 | 100.0 % |
| `src/LuaMath.cpp` | 1/1 | 100.0 % |
| `src/LuaMemory.cpp` | 3/3 | 100.0 % |
| `src/LuaObject.cpp` | 3/3 | 100.0 % |
| `src/LuaTable.cpp` | 17/21 | 65.4 % |
| `src/Material.cpp` | 3/3 | 100.0 % |
| `src/Memory.cpp` | 11/16 | 46.7 % |
| `src/Menu.cpp` | 29/36 | 49.3 % |
| `src/MenuCar.cpp` | 4/14 | 13.5 % |
| `src/MenuScene.cpp` | 26/32 | 50.1 % |
| `src/ModelBuffer.cpp` | 1/1 | 100.0 % |
| `src/ModelFile.cpp` | 2/3 | 46.4 % |
| `src/Music.cpp` | 9/9 | 100.0 % |
| `src/Network.cpp` | 25/37 | 33.5 % |
| `src/NetworkConnection.cpp` | 15/21 | 29.9 % |
| `src/NetworkPlayer.cpp` | 8/13 | 46.5 % |
| `src/NetworkRace.cpp` | 10/14 | 48.9 % |
| `src/NetworkScoring.cpp` | 37/46 | 39.7 % |
| `src/NetworkScript.cpp` | 20/24 | 79.1 % |
| `src/NetworkTransport.cpp` | 12/19 | 21.3 % |
| `src/NodeSwitch.cpp` | 1/2 | 43.5 % |
| `src/NodeTree.cpp` | 2/3 | 43.5 % |
| `src/ObjectParts.cpp` | 7/12 | 29.6 % |
| `src/PackedVector.cpp` | 1/2 | 57.7 % |
| `src/PacketSocket.cpp` | 4/5 | 66.5 % |
| `src/PacketStatistics.cpp` | 1/2 | 57.1 % |
| `src/ParticleSystem.cpp` | 21/39 | 20.2 % |
| `src/Phrases.cpp` | 1/4 | 24.7 % |
| `src/Player.cpp` | 6/18 | 14.5 % |
| `src/PlayerHud.cpp` | 6/12 | 20.6 % |
| `src/PlayerProfile.cpp` | 62/65 | 95.6 % |
| `src/Race.cpp` | 8/20 | 6.1 % |
| `src/RaceLocal.cpp` | 2/2 | 100.0 % |
| `src/RaceLoop.cpp` | 5/6 | 33.0 % |
| `src/RaceMessages.cpp` | 15/23 | 33.6 % |
| `src/RaceScreens.cpp` | 13/16 | 74.9 % |
| `src/RaceViewport.cpp` | 2/2 | 100.0 % |
| `src/RadixSort.cpp` | 0/2 | 0.0 % |
| `src/Ragdoll.cpp` | 6/24 | 13.6 % |
| `src/Random.cpp` | 2/2 | 100.0 % |
| `src/RenderDevice.cpp` | 64/76 | 55.7 % |
| `src/Replay.cpp` | 2/6 | 3.6 % |
| `src/Samples.cpp` | 4/4 | 100.0 % |
| `src/SaveDevice.cpp` | 17/22 | 54.5 % |
| `src/SaveFlow.cpp` | 6/12 | 15.6 % |
| `src/SaveGame.cpp` | 6/7 | 64.5 % |
| `src/SaveScript.cpp` | 29/29 | 100.0 % |
| `src/Scene.cpp` | 3/7 | 35.6 % |
| `src/SceneRenderer.cpp` | 2/4 | 49.8 % |
| `src/Scoring.cpp` | 22/36 | 19.9 % |
| `src/ScriptError.cpp` | 2/2 | 100.0 % |
| `src/ScriptHost.cpp` | 7/9 | 51.0 % |
| `src/SectorTree.cpp` | 0/3 | 0.0 % |
| `src/Segment.cpp` | 1/1 | 100.0 % |
| `src/Session.cpp` | 41/59 | 38.2 % |
| `src/SessionList.cpp` | 17/21 | 67.8 % |
| `src/SessionPlayer.cpp` | 19/25 | 66.1 % |
| `src/Settings.cpp` | 8/10 | 61.2 % |
| `src/Setup.cpp` | 10/13 | 63.8 % |
| `src/Shader.cpp` | 3/5 | 45.0 % |
| `src/ShaderTypes.cpp` | 8/8 | 100.0 % |
| `src/SkidMarks.cpp` | 4/7 | 45.6 % |
| `src/SkyDome.cpp` | 3/6 | 35.5 % |
| `src/Socket.cpp` | 3/6 | 26.7 % |
| `src/Sound.cpp` | 11/12 | 46.7 % |
| `src/SoundBank.cpp` | 4/6 | 59.9 % |
| `src/SoundFader.cpp` | 1/1 | 100.0 % |
| `src/Startup.cpp` | 14/19 | 40.7 % |
| `src/StateMachine.cpp` | 9/13 | 47.4 % |
| `src/Steering.cpp` | 5/7 | 22.3 % |
| `src/SurfaceSounds.cpp` | 3/4 | 39.5 % |
| `src/SystemLink.cpp` | 15/17 | 72.8 % |
| `src/Texture.cpp` | 10/11 | 87.8 % |
| `src/Timer.cpp` | 3/3 | 100.0 % |
| `src/Track.cpp` | 4/8 | 25.9 % |
| `src/TrackCameras.cpp` | 25/30 | 74.3 % |
| `src/TrackCollision.cpp` | 3/5 | 7.3 % |
| `src/TrackMap.cpp` | 0/6 | 0.0 % |
| `src/TrackNodes.cpp` | 2/6 | 20.8 % |
| `src/TrackObject.cpp` | 7/19 | 22.1 % |
| `src/TrackSection.cpp` | 2/5 | 27.1 % |
| `src/VectorMath.cpp` | 5/9 | 39.0 % |
| `src/VideoPlayer.cpp` | 22/31 | 45.7 % |
| `src/ViewVolume.cpp` | 0/2 | 0.0 % |
| `src/VirtualKeyboard.cpp` | 13/16 | 84.5 % |
| `src/VoiceManager.cpp` | 12/18 | 66.9 % |
| `src/Water.cpp` | 1/2 | 26.7 % |
| `src/Wheel.cpp` | 3/5 | 53.9 % |
| `src/Window.cpp` | 262/297 | 74.0 % |
| `src/WindowBorder.cpp` | 3/3 | 100.0 % |
| `src/WorldStep.cpp` | 3/5 | 58.9 % |
| `templates` | 79/92 | 55.0 % |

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
