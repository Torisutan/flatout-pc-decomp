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

Byte-identical: **36.23 %** of game code bytes `###########...................`  
Byte-identical: **71.96 %** of game functions `######################........`

| Stage | Functions | Code bytes |
|---|---:|---:|
| Byte-identical with the original | 2,148 (71.96 %) | 355,375 (36.23 %) |
| of these reviewed | 0 | 0 |
| Written, not yet byte-identical | 560 | 414,288 |
| Not yet written | 277 | 211,207 |
| **Game code total** | **2,985** | **980,870** |

Library code (C runtime, Lua, DirectX, FMOD, zlib, STL, unchanged functions of the Open Dynamics Engine) is excluded from the totals.

Copy protection is excluded as well since 24 December 2026: 195 functions with 35,847 bytes that no C++ source can give. They are not matched. This raised the percentage without new code.

Functions that nobody wrote are excluded as well once they are proved identical: 200 made by the compiler (deleting destructors, implicit constructors and the like) and 219 from
templates of the C++ library. They are compared too, but are no progress. The total therefore shrinks a little as more of them are found.
Functions made from templates of the game itself count (104 so far, row `templates` below). *This way of counting is new since 23 December 2026: it raised the figure by about*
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
| `include/Controller.h` | 1/1 | 100.0 % |
| `include/Font.h` | 1/2 | 35.8 % |
| `include/ForceFeedback.h` | 3/3 | 100.0 % |
| `include/LuaTable.h` | 14/14 | 100.0 % |
| `include/Material.h` | 1/1 | 100.0 % |
| `include/Phrases.h` | 1/1 | 100.0 % |
| `include/Player.h` | 1/1 | 100.0 % |
| `include/Shader.h` | 4/4 | 100.0 % |
| `include/Window.h` | 13/13 | 100.0 % |
| `src/AIDriver.cpp` | 15/22 | 63.1 % |
| `src/AILine.cpp` | 1/3 | 6.2 % |
| `src/AIManoeuvre.cpp` | 10/20 | 31.0 % |
| `src/ActiveNodes.cpp` | 5/14 | 11.4 % |
| `src/BallJoint.cpp` | 0/1 | 0.0 % |
| `src/BaseLibrary.cpp` | 9/9 | 100.0 % |
| `src/Bfs.cpp` | 46/49 | 91.9 % |
| `src/BodyRecord.cpp` | 1/3 | 1.6 % |
| `src/BoxBox.cpp` | 0/1 | 0.0 % |
| `src/BoxCuller.cpp` | 1/1 | 100.0 % |
| `src/Bzf.cpp` | 12/16 | 59.7 % |
| `src/Camera.cpp` | 54/62 | 62.7 % |
| `src/CameraEditor.cpp` | 31/34 | 76.4 % |
| `src/Car.cpp` | 19/42 | 19.9 % |
| `src/CarDamage.cpp` | 0/1 | 0.0 % |
| `src/CarEquipment.cpp` | 7/15 | 20.1 % |
| `src/CarLid.cpp` | 1/2 | 15.3 % |
| `src/CarLights.cpp` | 3/4 | 27.5 % |
| `src/CarModel.cpp` | 1/2 | 2.0 % |
| `src/CarPerformance.cpp` | 6/9 | 35.4 % |
| `src/CarShadow.cpp` | 9/10 | 97.1 % |
| `src/CarWorld.cpp` | 0/2 | 0.0 % |
| `src/CollisionQuery.cpp` | 1/10 | 9.4 % |
| `src/CollisionSound.cpp` | 6/8 | 32.9 % |
| `src/CollisionSpace.cpp` | 6/17 | 9.1 % |
| `src/CommandLine.cpp` | 2/3 | 59.6 % |
| `src/ConfigRegistry.cpp` | 2/3 | 17.8 % |
| `src/Contacts.cpp` | 2/5 | 17.4 % |
| `src/Controller.cpp` | 44/45 | 86.4 % |
| `src/Credits.cpp` | 1/1 | 100.0 % |
| `src/DeviceBuffers.cpp` | 12/12 | 100.0 % |
| `src/DeviceTexture.cpp` | 18/31 | 37.5 % |
| `src/DisplayModes.cpp` | 1/3 | 6.7 % |
| `src/Drivetrain.cpp` | 4/4 | 100.0 % |
| `src/DynamicObject.cpp` | 11/19 | 20.1 % |
| `src/Encryption.cpp` | 1/1 | 100.0 % |
| `src/Engine.cpp` | 10/13 | 23.2 % |
| `src/EngineSound.cpp` | 3/9 | 5.0 % |
| `src/File.cpp` | 9/9 | 100.0 % |
| `src/Flares.cpp` | 1/4 | 5.8 % |
| `src/Font.cpp` | 13/13 | 100.0 % |
| `src/FontManager.cpp` | 7/7 | 100.0 % |
| `src/ForceEffects.cpp` | 10/10 | 100.0 % |
| `src/ForceFeedback.cpp` | 22/25 | 86.8 % |
| `src/FullScreenImage.cpp` | 2/5 | 10.7 % |
| `src/GUI.cpp` | 60/69 | 67.6 % |
| `src/Game.cpp` | 14/19 | 49.9 % |
| `src/GameScript.cpp` | 54/54 | 100.0 % |
| `src/GameSpy.cpp` | 6/6 | 100.0 % |
| `src/Gearbox.cpp` | 3/7 | 13.0 % |
| `src/HighScores.cpp` | 3/5 | 13.5 % |
| `src/HingedObject.cpp` | 3/5 | 50.6 % |
| `src/Image.cpp` | 5/8 | 39.2 % |
| `src/IngameMap.cpp` | 1/2 | 7.9 % |
| `src/IngameMenu.cpp` | 23/45 | 28.5 % |
| `src/InputHandler.cpp` | 6/6 | 100.0 % |
| `src/Inventory.cpp` | 9/9 | 100.0 % |
| `src/InventoryScript.cpp` | 5/6 | 72.0 % |
| `src/IslandStep.cpp` | 0/2 | 0.0 % |
| `src/Joint.cpp` | 9/26 | 21.4 % |
| `src/JoystickController.cpp` | 33/36 | 80.0 % |
| `src/Joysticks.cpp` | 11/13 | 90.2 % |
| `src/LcpSolver.cpp` | 0/4 | 0.0 % |
| `src/Light.cpp` | 15/20 | 72.0 % |
| `src/LineBatch.cpp` | 7/7 | 100.0 % |
| `src/LinearSolver.cpp` | 0/6 | 0.0 % |
| `src/LoadingScreen.cpp` | 5/6 | 58.3 % |
| `src/LodSet.cpp` | 2/2 | 100.0 % |
| `src/LuaMath.cpp` | 1/1 | 100.0 % |
| `src/LuaMemory.cpp` | 3/3 | 100.0 % |
| `src/LuaObject.cpp` | 3/3 | 100.0 % |
| `src/LuaState.cpp` | 3/5 | 27.2 % |
| `src/LuaTable.cpp` | 16/16 | 100.0 % |
| `src/Material.cpp` | 3/3 | 100.0 % |
| `src/Memory.cpp` | 13/16 | 60.9 % |
| `src/Menu.cpp` | 29/36 | 49.3 % |
| `src/MenuCar.cpp` | 9/14 | 29.1 % |
| `src/MenuScene.cpp` | 7/10 | 24.8 % |
| `src/MenuSceneScript.cpp` | 21/24 | 60.2 % |
| `src/ModelBuffer.cpp` | 1/1 | 100.0 % |
| `src/ModelFile.cpp` | 3/4 | 6.9 % |
| `src/Music.cpp` | 9/9 | 100.0 % |
| `src/Network.cpp` | 29/37 | 44.3 % |
| `src/NetworkConnection.cpp` | 17/21 | 40.1 % |
| `src/NetworkPlayer.cpp` | 9/13 | 54.8 % |
| `src/NetworkRace.cpp` | 11/14 | 53.3 % |
| `src/NetworkScoring.cpp` | 39/46 | 47.9 % |
| `src/NetworkScript.cpp` | 22/24 | 90.7 % |
| `src/NetworkTransport.cpp` | 12/19 | 21.3 % |
| `src/NodeSwitch.cpp` | 1/2 | 43.5 % |
| `src/NodeTree.cpp` | 3/3 | 100.0 % |
| `src/ObjectParts.cpp` | 8/12 | 35.2 % |
| `src/PackedVector.cpp` | 1/2 | 57.7 % |
| `src/PacketSocket.cpp` | 4/5 | 66.5 % |
| `src/PacketStatistics.cpp` | 2/2 | 100.0 % |
| `src/ParticleSystem.cpp` | 25/47 | 26.2 % |
| `src/Phrases.cpp` | 5/7 | 74.8 % |
| `src/PhysicsWorld.cpp` | 13/18 | 54.3 % |
| `src/Player.cpp` | 9/18 | 31.4 % |
| `src/PlayerHud.cpp` | 7/12 | 22.2 % |
| `src/PlayerProfile.cpp` | 64/65 | 98.4 % |
| `src/Race.cpp` | 14/23 | 17.3 % |
| `src/RaceLocal.cpp` | 2/2 | 100.0 % |
| `src/RaceLoop.cpp` | 5/7 | 12.8 % |
| `src/RaceMessages.cpp` | 16/23 | 38.7 % |
| `src/RaceScreens.cpp` | 15/16 | 84.2 % |
| `src/RaceViewport.cpp` | 2/2 | 100.0 % |
| `src/RadixSort.cpp` | 0/2 | 0.0 % |
| `src/Ragdoll.cpp` | 21/29 | 57.3 % |
| `src/Random.cpp` | 2/2 | 100.0 % |
| `src/RenderDevice.cpp` | 67/79 | 58.1 % |
| `src/Replay.cpp` | 2/6 | 3.6 % |
| `src/Samples.cpp` | 4/4 | 100.0 % |
| `src/SaveDevice.cpp` | 19/22 | 73.3 % |
| `src/SaveFlow.cpp` | 6/12 | 15.6 % |
| `src/SaveGame.cpp` | 7/8 | 67.2 % |
| `src/SaveScript.cpp` | 29/29 | 100.0 % |
| `src/Scene.cpp` | 13/19 | 13.5 % |
| `src/SceneRenderer.cpp` | 7/11 | 14.8 % |
| `src/Scoring.cpp` | 27/36 | 31.6 % |
| `src/ScriptError.cpp` | 2/2 | 100.0 % |
| `src/ScriptHost.cpp` | 8/9 | 89.5 % |
| `src/SectorTree.cpp` | 3/4 | 69.3 % |
| `src/Segment.cpp` | 2/3 | 42.5 % |
| `src/Session.cpp` | 51/59 | 61.4 % |
| `src/SessionList.cpp` | 19/21 | 77.0 % |
| `src/SessionPlayer.cpp` | 22/25 | 78.2 % |
| `src/Settings.cpp` | 8/10 | 61.2 % |
| `src/Setup.cpp` | 10/13 | 63.8 % |
| `src/Shader.cpp` | 4/5 | 66.7 % |
| `src/ShaderTypes.cpp` | 8/8 | 100.0 % |
| `src/SkidMarks.cpp` | 4/7 | 45.6 % |
| `src/SkyDome.cpp` | 5/10 | 32.0 % |
| `src/Socket.cpp` | 3/6 | 26.7 % |
| `src/Sound.cpp` | 11/12 | 46.7 % |
| `src/SoundBank.cpp` | 4/6 | 59.9 % |
| `src/SoundFader.cpp` | 1/1 | 100.0 % |
| `src/Startup.cpp` | 16/19 | 50.8 % |
| `src/StateMachine.cpp` | 12/13 | 59.8 % |
| `src/Steering.cpp` | 5/7 | 22.3 % |
| `src/SurfaceSounds.cpp` | 3/4 | 39.5 % |
| `src/SystemLink.cpp` | 16/18 | 55.1 % |
| `src/Texture.cpp` | 10/11 | 87.8 % |
| `src/Timer.cpp` | 3/3 | 100.0 % |
| `src/Track.cpp` | 4/9 | 23.3 % |
| `src/TrackCameras.cpp` | 29/30 | 90.5 % |
| `src/TrackCollision.cpp` | 5/5 | 100.0 % |
| `src/TrackMap.cpp` | 0/6 | 0.0 % |
| `src/TrackNodes.cpp` | 2/6 | 20.8 % |
| `src/TrackObject.cpp` | 21/32 | 32.5 % |
| `src/TrackSection.cpp` | 4/5 | 89.3 % |
| `src/VectorMath.cpp` | 6/10 | 49.2 % |
| `src/VideoPlayer.cpp` | 24/31 | 54.5 % |
| `src/ViewVolume.cpp` | 0/2 | 0.0 % |
| `src/VirtualKeyboard.cpp` | 15/16 | 88.7 % |
| `src/VoiceManager.cpp` | 16/18 | 88.3 % |
| `src/Water.cpp` | 1/2 | 26.7 % |
| `src/Wheel.cpp` | 7/9 | 63.3 % |
| `src/Window.cpp` | 275/298 | 79.7 % |
| `src/WindowBorder.cpp` | 3/3 | 100.0 % |
| `src/WorldStep.cpp` | 3/5 | 58.9 % |
| `src/lmem.c` | 0/2 | 0.0 % |
| `templates` | 104/110 | 59.3 % |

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
