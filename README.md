# flatout-pc-decomp

A work-in-progress decompilation of **FlatOut** for Windows (`flatout.exe` v1.1, Bugbear Entertainment, 2004, built with
Visual C++ .NET 2003 / DirectX 9): C++ source whose goal is byte-identical output from the original compiler, function by
function.

**This repository contains no files of the game.** You need your own legally obtained copy, plus the original toolchain,
to verify anything. Executables, game data, toolchains, SDKs and disassembly are deliberately excluded.

The project is at an early stage. The source does not link to a playable game.

**SDL port:** [flatout-pc-sdl](https://github.com/Torisutan/flatout-pc-sdl), the platform independent port based on this decompilation.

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

Byte-identical: **51.26 %** of game code bytes `###############...............`  
Byte-identical: **85.77 %** of game functions `##########################....`

| Stage | Functions | Code bytes |
|---|---:|---:|
| Byte-identical with the original | 2,507 (85.77 %) | 499,227 (51.26 %) |
| of these reviewed | 0 | 0 |
| Written, not yet byte-identical | 416 | 474,635 |
| Not yet written | 0 | 0 |
| **Game code total** | **2,923** | **973,862** |

Library code (C runtime, Lua, DirectX, FMOD, zlib, STL, unchanged functions of the Open Dynamics Engine) is excluded from the totals.

Copy protection is excluded as well since 24 December 2026: 238 functions with 41,062 bytes that no C++ source can give, since 25 December 2026 including 42 functions that only these use. They are not matched. This raised the percentage without new code.

Functions that nobody wrote are excluded as well once they are proved identical: 212 made by the compiler (deleting destructors, implicit constructors and the like) and 226 from
templates of the C++ library. They are compared too, but are no progress. The total therefore shrinks a little as more of them are found.
Functions made from templates of the game itself count (115 so far, row `templates` below). *This way of counting is new since 23 December 2026: it raised the figure by about*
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
| `include/Controller.h` | 1/1 | 100.0 % |
| `include/Font.h` | 2/2 | 100.0 % |
| `include/ForceFeedback.h` | 3/3 | 100.0 % |
| `include/LinearSolver.h` | 1/1 | 100.0 % |
| `include/LuaTable.h` | 13/13 | 100.0 % |
| `include/Material.h` | 1/1 | 100.0 % |
| `include/Network.h` | 1/1 | 100.0 % |
| `include/Phrases.h` | 1/1 | 100.0 % |
| `include/Player.h` | 1/1 | 100.0 % |
| `include/Shader.h` | 4/4 | 100.0 % |
| `include/Window.h` | 13/13 | 100.0 % |
| `src/AIDriver.cpp` | 26/29 | 67.2 % |
| `src/AILine.cpp` | 1/3 | 6.2 % |
| `src/AIManoeuvre.cpp` | 18/22 | 69.9 % |
| `src/ActiveNodes.cpp` | 10/17 | 32.8 % |
| `src/BallJoint.cpp` | 0/2 | 0.0 % |
| `src/BaseLibrary.cpp` | 9/9 | 100.0 % |
| `src/Bfs.cpp` | 49/49 | 100.0 % |
| `src/BodyRecord.cpp` | 1/4 | 1.3 % |
| `src/BoxBox.cpp` | 0/2 | 0.0 % |
| `src/BoxCuller.cpp` | 1/2 | 3.5 % |
| `src/Bzf.cpp` | 12/16 | 59.7 % |
| `src/Camera.cpp` | 61/72 | 49.9 % |
| `src/CameraEditor.cpp` | 33/37 | 75.6 % |
| `src/Car.cpp` | 36/60 | 24.6 % |
| `src/CarDamage.cpp` | 0/1 | 0.0 % |
| `src/CarEquipment.cpp` | 12/16 | 55.7 % |
| `src/CarLid.cpp` | 4/8 | 32.6 % |
| `src/CarLights.cpp` | 3/5 | 18.1 % |
| `src/CarModel.cpp` | 1/2 | 2.0 % |
| `src/CarPerformance.cpp` | 9/9 | 100.0 % |
| `src/CarShadow.cpp` | 10/12 | 37.7 % |
| `src/CarWorld.cpp` | 1/2 | 54.2 % |
| `src/CollisionQuery.cpp` | 3/11 | 13.2 % |
| `src/CollisionSound.cpp` | 8/8 | 100.0 % |
| `src/CollisionSpace.cpp` | 12/18 | 35.1 % |
| `src/CommandLine.cpp` | 3/3 | 100.0 % |
| `src/ConfigRegistry.cpp` | 2/3 | 17.8 % |
| `src/Contacts.cpp` | 3/6 | 8.8 % |
| `src/Controller.cpp` | 45/45 | 100.0 % |
| `src/CopyMemory.cpp` | 2/3 | 23.8 % |
| `src/Credits.cpp` | 1/2 | 31.5 % |
| `src/DeviceBuffers.cpp` | 12/12 | 100.0 % |
| `src/DeviceTexture.cpp` | 24/32 | 78.3 % |
| `src/DisplayModes.cpp` | 2/3 | 54.8 % |
| `src/Drivetrain.cpp` | 4/4 | 100.0 % |
| `src/DynamicObject.cpp` | 19/25 | 58.3 % |
| `src/Encryption.cpp` | 1/1 | 100.0 % |
| `src/Engine.cpp` | 16/16 | 100.0 % |
| `src/EngineSound.cpp` | 5/9 | 12.9 % |
| `src/EquipmentList.cpp` | 5/5 | 100.0 % |
| `src/File.cpp` | 10/10 | 100.0 % |
| `src/Flares.cpp` | 1/5 | 4.9 % |
| `src/Font.cpp` | 13/13 | 100.0 % |
| `src/FontManager.cpp` | 7/7 | 100.0 % |
| `src/ForceEffects.cpp` | 10/10 | 100.0 % |
| `src/ForceFeedback.cpp` | 25/25 | 100.0 % |
| `src/FullScreenImage.cpp` | 3/5 | 19.3 % |
| `src/GUI.cpp` | 63/70 | 69.6 % |
| `src/Game.cpp` | 15/19 | 53.6 % |
| `src/GameScript.cpp` | 56/56 | 100.0 % |
| `src/GameSpy.cpp` | 6/6 | 100.0 % |
| `src/Gearbox.cpp` | 6/7 | 82.8 % |
| `src/HighScores.cpp` | 6/8 | 25.5 % |
| `src/HingedObject.cpp` | 4/6 | 41.3 % |
| `src/Image.cpp` | 5/8 | 39.2 % |
| `src/IngameMap.cpp` | 1/2 | 7.9 % |
| `src/IngameMenu.cpp` | 25/45 | 33.0 % |
| `src/InputHandler.cpp` | 6/6 | 100.0 % |
| `src/Inventory.cpp` | 4/4 | 100.0 % |
| `src/InventoryScript.cpp` | 5/6 | 72.0 % |
| `src/IslandStep.cpp` | 3/5 | 19.8 % |
| `src/Joint.cpp` | 23/31 | 50.1 % |
| `src/JoystickController.cpp` | 33/36 | 80.0 % |
| `src/Joysticks.cpp` | 11/13 | 90.2 % |
| `src/LcpSolver.cpp` | 3/8 | 10.4 % |
| `src/Light.cpp` | 20/23 | 68.8 % |
| `src/LineBatch.cpp` | 7/7 | 100.0 % |
| `src/LinearSolver.cpp` | 3/6 | 59.5 % |
| `src/LoadingScreen.cpp` | 5/6 | 58.3 % |
| `src/LodSet.cpp` | 2/2 | 100.0 % |
| `src/LuaMath.cpp` | 1/1 | 100.0 % |
| `src/LuaMemory.cpp` | 3/3 | 100.0 % |
| `src/LuaObject.cpp` | 3/3 | 100.0 % |
| `src/LuaState.cpp` | 4/5 | 87.4 % |
| `src/LuaTable.cpp` | 16/16 | 100.0 % |
| `src/LuaValue.cpp` | 1/1 | 100.0 % |
| `src/Material.cpp` | 3/3 | 100.0 % |
| `src/Memory.cpp` | 14/16 | 71.3 % |
| `src/Menu.cpp` | 34/36 | 77.7 % |
| `src/MenuCar.cpp` | 9/14 | 29.1 % |
| `src/MenuScene.cpp` | 7/10 | 24.8 % |
| `src/MenuSceneScript.cpp` | 23/24 | 96.0 % |
| `src/ModelBuffer.cpp` | 1/1 | 100.0 % |
| `src/ModelFile.cpp` | 3/4 | 6.9 % |
| `src/MotionTrack.cpp` | 1/2 | 2.6 % |
| `src/Music.cpp` | 9/9 | 100.0 % |
| `src/Network.cpp` | 31/37 | 64.6 % |
| `src/NetworkConnection.cpp` | 19/20 | 75.2 % |
| `src/NetworkPlayer.cpp` | 12/13 | 82.5 % |
| `src/NetworkRace.cpp` | 13/14 | 81.0 % |
| `src/NetworkScoring.cpp` | 39/46 | 47.9 % |
| `src/NetworkScript.cpp` | 24/24 | 100.0 % |
| `src/NetworkTransport.cpp` | 17/19 | 81.2 % |
| `src/NodeSwitch.cpp` | 2/2 | 100.0 % |
| `src/NodeTree.cpp` | 3/3 | 100.0 % |
| `src/ObjectParts.cpp` | 8/12 | 35.2 % |
| `src/PackedVector.cpp` | 1/2 | 57.7 % |
| `src/PacketSocket.cpp` | 4/5 | 66.5 % |
| `src/PacketStatistics.cpp` | 2/2 | 100.0 % |
| `src/ParticleSystem.cpp` | 38/61 | 24.9 % |
| `src/Phrases.cpp` | 7/9 | 77.6 % |
| `src/PhysicsWorld.cpp` | 16/21 | 37.3 % |
| `src/Player.cpp` | 15/22 | 34.7 % |
| `src/PlayerHud.cpp` | 8/12 | 32.1 % |
| `src/PlayerProfile.cpp` | 64/65 | 98.4 % |
| `src/Protection.cpp` | 32/33 | 95.9 % |
| `src/Race.cpp` | 21/25 | 60.3 % |
| `src/RaceLocal.cpp` | 2/2 | 100.0 % |
| `src/RaceLoop.cpp` | 5/7 | 12.8 % |
| `src/RaceMessages.cpp` | 21/23 | 68.0 % |
| `src/RaceScreens.cpp` | 16/16 | 100.0 % |
| `src/RaceViewport.cpp` | 2/2 | 100.0 % |
| `src/RadixSort.cpp` | 0/2 | 0.0 % |
| `src/Ragdoll.cpp` | 24/31 | 36.6 % |
| `src/Random.cpp` | 2/2 | 100.0 % |
| `src/RenderDevice.cpp` | 71/80 | 70.9 % |
| `src/Replay.cpp` | 4/4 | 100.0 % |
| `src/Samples.cpp` | 4/4 | 100.0 % |
| `src/SaveDevice.cpp` | 19/22 | 73.3 % |
| `src/SaveFlow.cpp` | 6/12 | 15.6 % |
| `src/SaveGame.cpp` | 8/8 | 100.0 % |
| `src/SaveScript.cpp` | 29/29 | 100.0 % |
| `src/Scene.cpp` | 16/21 | 15.2 % |
| `src/SceneRenderer.cpp` | 8/11 | 16.6 % |
| `src/Scoring.cpp` | 31/36 | 50.7 % |
| `src/ScriptError.cpp` | 2/2 | 100.0 % |
| `src/ScriptHost.cpp` | 8/9 | 89.5 % |
| `src/SectorTree.cpp` | 3/4 | 69.3 % |
| `src/Segment.cpp` | 2/3 | 42.5 % |
| `src/Session.cpp` | 51/59 | 61.4 % |
| `src/SessionList.cpp` | 20/20 | 100.0 % |
| `src/SessionPlayer.cpp` | 24/25 | 90.9 % |
| `src/Settings.cpp` | 10/10 | 100.0 % |
| `src/Setup.cpp` | 11/13 | 67.6 % |
| `src/Shader.cpp` | 4/5 | 66.7 % |
| `src/ShaderTypes.cpp` | 8/8 | 100.0 % |
| `src/SkidMarks.cpp` | 5/8 | 24.3 % |
| `src/SkyDome.cpp` | 6/10 | 39.9 % |
| `src/Socket.cpp` | 6/6 | 100.0 % |
| `src/Sound.cpp` | 12/12 | 100.0 % |
| `src/SoundBank.cpp` | 5/6 | 74.0 % |
| `src/SoundFader.cpp` | 1/1 | 100.0 % |
| `src/Startup.cpp` | 19/19 | 100.0 % |
| `src/StateMachine.cpp` | 13/13 | 100.0 % |
| `src/Steering.cpp` | 7/8 | 54.0 % |
| `src/SurfaceSounds.cpp` | 4/4 | 100.0 % |
| `src/SystemLink.cpp` | 17/18 | 90.1 % |
| `src/Texture.cpp` | 10/11 | 87.8 % |
| `src/Timer.cpp` | 3/3 | 100.0 % |
| `src/Track.cpp` | 7/11 | 24.2 % |
| `src/TrackCameras.cpp` | 30/30 | 100.0 % |
| `src/TrackCollision.cpp` | 5/9 | 15.6 % |
| `src/TrackLoader.cpp` | 0/1 | 0.0 % |
| `src/TrackMap.cpp` | 4/6 | 44.3 % |
| `src/TrackNodes.cpp` | 5/6 | 68.2 % |
| `src/TrackObject.cpp` | 39/54 | 31.1 % |
| `src/TrackSection.cpp` | 5/6 | 62.8 % |
| `src/VectorMath.cpp` | 16/20 | 67.8 % |
| `src/VideoPlayer.cpp` | 26/31 | 61.8 % |
| `src/ViewVolume.cpp` | 2/2 | 100.0 % |
| `src/VirtualKeyboard.cpp` | 15/16 | 88.7 % |
| `src/VoiceManager.cpp` | 16/18 | 88.3 % |
| `src/Water.cpp` | 1/2 | 26.7 % |
| `src/Wheel.cpp` | 14/16 | 36.3 % |
| `src/Window.cpp` | 282/298 | 84.5 % |
| `src/WindowBorder.cpp` | 3/3 | 100.0 % |
| `src/WorldStep.cpp` | 4/5 | 84.1 % |
| `src/lmem.c` | 0/2 | 0.0 % |
| `templates` | 114/116 | 84.6 % |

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
