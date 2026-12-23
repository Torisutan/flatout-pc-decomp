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

Byte-identical: **1.36 %** of game code bytes `..............................`  
Byte-identical: **3.28 %** of game functions `#.............................`

| Stage | Functions | Code bytes |
|---|---:|---:|
| Byte-identical with the original | 120 (3.28 %) | 14,587 (1.36 %) |
| of these reviewed | 0 | 0 |
| Written, not yet byte-identical | 48 | 10,485 |
| Not yet written | 3,487 | 1,049,060 |
| **Game code total** | **3,655** | **1,074,132** |

Library code (C runtime, Lua, DirectX, FMOD, zlib) is excluded from the totals.

<details><summary>Per source file</summary>

| Source file | Functions byte-identical | Bytes byte-identical |
|---|---:|---:|
| `src/CarPerformance.cpp` | 2/5 | 21.3 % |
| `src/CollisionSound.cpp` | 2/2 | 100.0 % |
| `src/Drivetrain.cpp` | 3/4 | 73.2 % |
| `src/Engine.cpp` | 3/5 | 17.6 % |
| `src/ForceEffects.cpp` | 12/13 | 98.3 % |
| `src/ForceFeedback.cpp` | 11/25 | 37.0 % |
| `src/GUI.cpp` | 15/17 | 88.4 % |
| `src/Gearbox.cpp` | 3/4 | 80.0 % |
| `src/JoystickController.cpp` | 10/19 | 23.4 % |
| `src/Joysticks.cpp` | 8/13 | 57.6 % |
| `src/Memory.cpp` | 10/16 | 45.3 % |
| `src/MenuScene.cpp` | 14/14 | 100.0 % |
| `src/Music.cpp` | 4/4 | 100.0 % |
| `src/Random.cpp` | 2/2 | 100.0 % |
| `src/Samples.cpp` | 1/1 | 100.0 % |
| `src/Sound.cpp` | 8/8 | 100.0 % |
| `src/SoundBank.cpp` | 2/3 | 59.1 % |
| `src/SoundFader.cpp` | 1/1 | 100.0 % |
| `src/Steering.cpp` | 4/4 | 100.0 % |
| `src/VectorMath.cpp` | 5/8 | 48.6 % |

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
