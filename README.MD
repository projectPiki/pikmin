Pikmin  
[![Status Badge]][Status URL] [![Discord Badge]][Discord URL]
===

[Status Badge]: https://github.com/projectPiki/pikmin/actions/workflows/build.yml/badge.svg
[Status URL]: https://github.com/projectPiki/pikmin/actions/workflows/build.yml

[Discord Badge]: https://img.shields.io/discord/933849697485983765?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[Discord URL]: https://discord.gg/CWKqYMePX8

A complete matching decompilation of Pikmin (GameCube, 2001).

## Index

- [Supported Versions](#supported-versions)
- [Dependencies](#dependencies)
  - [Windows](#windows)
  - [macOS](#macos)
  - [Linux](#linux)
- [Building](#building)
- [Diffing](#diffing)
- [Coding Style](#coding-style)

## Supported Versions

[GPIE01_00 URL]: https://decomp.dev/projectPiki/pikmin?version=GPIE01_00
[GPIE01_01 URL]: https://decomp.dev/projectPiki/pikmin?version=GPIE01_01
[GPIJ01_01 URL]: https://decomp.dev/projectPiki/pikmin?version=GPIJ01_01
[GPIJ01_02 URL]: https://decomp.dev/projectPiki/pikmin?version=GPIJ01_02
[GPIP01_00 URL]: https://decomp.dev/projectPiki/pikmin?version=GPIP01_00
[G98E01_PIKIDEMO URL]: https://decomp.dev/projectPiki/pikmin?version=G98E01_PIKIDEMO
[DPIJ01_PIKIDEMO URL]: https://decomp.dev/projectPiki/pikmin?version=DPIJ01_PIKIDEMO
[G98P01_PIKIDEMO URL]: https://decomp.dev/projectPiki/pikmin?version=G98P01_PIKIDEMO

[GPIE01_00 Code]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIE01_00&mode=shield&measure=code&label=Code
[GPIE01_01 Code]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIE01_01&mode=shield&measure=code&label=Code
[GPIJ01_01 Code]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIJ01_01&mode=shield&measure=code&label=Code
[GPIJ01_02 Code]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIJ01_02&mode=shield&measure=code&label=Code
[GPIP01_00 Code]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIP01_00&mode=shield&measure=code&label=Code
[G98E01_PIKIDEMO Code]: https://decomp.dev/projectPiki/pikmin.svg?version=G98E01_PIKIDEMO&mode=shield&measure=code&label=Code
[DPIJ01_PIKIDEMO Code]: https://decomp.dev/projectPiki/pikmin.svg?version=DPIJ01_PIKIDEMO&mode=shield&measure=code&label=Code
[G98P01_PIKIDEMO Code]: https://decomp.dev/projectPiki/pikmin.svg?version=G98P01_PIKIDEMO&mode=shield&measure=code&label=Code

[GPIE01_00 Data]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIE01_00&mode=shield&measure=complete_data_percent&label=Data
[GPIE01_01 Data]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIE01_01&mode=shield&measure=complete_data_percent&label=Data
[GPIJ01_01 Data]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIJ01_01&mode=shield&measure=complete_data_percent&label=Data
[GPIJ01_02 Data]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIJ01_02&mode=shield&measure=complete_data_percent&label=Data
[GPIP01_00 Data]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIP01_00&mode=shield&measure=complete_data_percent&label=Data
[G98E01_PIKIDEMO Data]: https://decomp.dev/projectPiki/pikmin.svg?version=G98E01_PIKIDEMO&mode=shield&measure=complete_data_percent&label=Data
[DPIJ01_PIKIDEMO Data]: https://decomp.dev/projectPiki/pikmin.svg?version=DPIJ01_PIKIDEMO&mode=shield&measure=complete_data_percent&label=Data
[G98P01_PIKIDEMO Data]: https://decomp.dev/projectPiki/pikmin.svg?version=G98P01_PIKIDEMO&mode=shield&measure=complete_data_percent&label=Data

[GPIE01_00 Link]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIE01_00&mode=shield&measure=complete_code&label=Linked
[GPIE01_01 Link]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIE01_01&mode=shield&measure=complete_code&label=Linked
[GPIJ01_01 Link]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIJ01_01&mode=shield&measure=complete_code&label=Linked
[GPIJ01_02 Link]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIJ01_02&mode=shield&measure=complete_code&label=Linked
[GPIP01_00 Link]: https://decomp.dev/projectPiki/pikmin.svg?version=GPIP01_00&mode=shield&measure=complete_code&label=Linked
[G98E01_PIKIDEMO Link]: https://decomp.dev/projectPiki/pikmin.svg?version=G98E01_PIKIDEMO&mode=shield&measure=complete_code&label=Linked
[DPIJ01_PIKIDEMO Link]: https://decomp.dev/projectPiki/pikmin.svg?version=DPIJ01_PIKIDEMO&mode=shield&measure=complete_code&label=Linked
[G98P01_PIKIDEMO Link]: https://decomp.dev/projectPiki/pikmin.svg?version=G98P01_PIKIDEMO&mode=shield&measure=complete_code&label=Linked

|Version|Release|Code Matched|Data Matched|Translation Units|
|-|-|-|-|-|
|`GPIE01_00`|USA (Rev 0)|[![GPIE01_00 Code]][GPIE01_00 URL]|[![GPIE01_00 Data]][GPIE01_00 URL]|[![GPIE01_00 Link]][GPIE01_00 URL]|
|`GPIE01_01`|USA (Rev 1)|[![GPIE01_01 Code]][GPIE01_01 URL]|[![GPIE01_01 Data]][GPIE01_01 URL]|[![GPIE01_01 Link]][GPIE01_01 URL]|
|`GPIJ01_01`|JPN (Rev 1)|[![GPIJ01_01 Code]][GPIJ01_01 URL]|[![GPIJ01_01 Data]][GPIJ01_01 URL]|[![GPIJ01_01 Link]][GPIJ01_01 URL]|
|`GPIJ01_02`|JPN (Rev 2)|[![GPIJ01_02 Code]][GPIJ01_02 URL]|[![GPIJ01_02 Data]][GPIJ01_02 URL]|[![GPIJ01_02 Link]][GPIJ01_02 URL]|
|`GPIP01_00`|PAL (Rev 0)|[![GPIP01_00 Code]][GPIP01_00 URL]|[![GPIP01_00 Data]][GPIP01_00 URL]|[![GPIP01_00 Link]][GPIP01_00 URL]|
|`G98E01_PIKIDEMO`|USA Demo|[![G98E01_PIKIDEMO Code]][G98E01_PIKIDEMO URL]|[![G98E01_PIKIDEMO Data]][G98E01_PIKIDEMO URL]|[![G98E01_PIKIDEMO Link]][G98E01_PIKIDEMO URL]|
|`DPIJ01_PIKIDEMO`|JPN Demo|[![DPIJ01_PIKIDEMO Code]][DPIJ01_PIKIDEMO URL]|[![DPIJ01_PIKIDEMO Data]][DPIJ01_PIKIDEMO URL]|[![DPIJ01_PIKIDEMO Link]][DPIJ01_PIKIDEMO URL]|
|`G98P01_PIKIDEMO`|PAL Demo|[![G98P01_PIKIDEMO Code]][G98P01_PIKIDEMO URL]|[![G98P01_PIKIDEMO Data]][G98P01_PIKIDEMO URL]|[![G98P01_PIKIDEMO Link]][G98P01_PIKIDEMO URL]|

Note: this repository contains **no game assets** - an existing copy of the game is required.

- `G98E01_PIKIDEMO` comes from...
  - "USA Interactive Multi-Game Demo Disc - January 2002" under the name "zz_PikminDemo-1210.tgc".
- `DPIJ01_PIKIDEMO` comes from...
  - "店頭ゲームデモディスク Oct'2001" (also known as "Pikmin Jitsuen-you Demo Disc") under the name "zz_pikmin_game/PikiDemo.tgc".
  - "店頭ゲームデモディスク Nov'2001" (also known as "Dairantou Smash Brothers DX Jitsuen-you Demo Disc") under the name "yyy_PikiDemo.tgc"
- `G98P01_PIKIDEMO` comes from...
  - "Europe Interactive Multi-Game Demo Disc - May 2002" under the name "zz_PikiDemo.tgc".

## Dependencies

### Windows

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, [objdiff](#diffing) is unable to get filesystem notifications for automatic rebuilds.

1. Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
   - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
2. Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
   - Quick install via pip: `pip install ninja`

### Mac OS

1. Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):
   ```sh
   brew install ninja
   ```
2. Install [wine-crossover](https://github.com/Gcenx/homebrew-wine):
   ```sh
   brew install --cask --no-quarantine gcenx/wine/wine-crossover
   ```

After OS upgrades, if macOS complains about `Wine Crossover.app` being unverified, you can unquarantine it using:
```sh
sudo xattr -rd com.apple.quarantine '/Applications/Wine Crossover.app'
```

### Linux

1. Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).
2. For non-x86(_64) platforms: Install wine from your package manager.
   - For x86(_64), [wibo](https://github.com/decompals/wibo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

## Building

1. Clone the repository:
   ```sh
   git clone https://github.com/projectPiki/pikmin.git
   ```
2. Copy your game's disc image to `orig/GPIE01_01`. (Or the appropriate version folder.)
   - Supported formats: ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ, TGC
   - After the initial build, the disc image can be deleted to save space.
3. Configure:
   ```sh
   python configure.py
   ```
   By default, this configures for a matching build of USA Revision 1 (`GPIE01_01`). To build other versions , add `--version <VERSION_ID>`. Add `--help` to see all available options.
3. Build:
   ```sh
   ninja
   ```

## Diffing

Once the initial build succeeds, an `objdiff.json` should exist in the project root.

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically.

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `configure.py`, `splits.txt` or `symbols.txt`.

## Coding Style

Our clang-format rules require clang-format 21 at minimum. Your installed version can be checked with the command `clang-format --version`. It is recommended that one use the latest clang-format version to avoid formatting regressions. Most IDEs have support or plugins for formatting code as one writes it using clang-format; this is the best way to use it. We also have a handful of [coding style guidelines on our wiki](https://github.com/projectPiki/pikmin/wiki/Coding-Style-Guidelines) that go beyond what clang-format enforces.

If for some reason you must format all source files in the repository, then there are scripts in this repository to do so, but one must have clang-format installed in a way that is accessible from the command line to use them.

### Windows

There are three options to install clang-format:

1. Install just clang-format via the [PyPI package manager](https://pypi.org/).
   ```
   python -m pip install clang-format
   ```
   If you receive the following warning, add the script path mentioned in it to your `%PATH%` environment variable.
   ```
   WARNING: The script clang-format.exe is installed in '...' which is not on PATH.
   ```
2. Install all of LLVM to obtain, among other programs, clang-format. You may either obtain an installer via winget or via the [official LLVM Download Page](https://releases.llvm.org/). It will be necessary to add the LLVM install directory (the default is `C:\Program Files\LLVM\bin`) to your `%PATH%` environment variable.
   ```
   winget install -e --id LLVM.LLVM
   ```
3. Otherwise obtain a sufficient `clang-format.exe` binary and put it in the root of this repository. The script can find it from there.

Run the command `.\format-files.bat` from the root of this repository to format all files.

### Mac OS

Install clang-format via the [Homebrew package manager](https://brew.sh/).
```sh
brew install clang-format
```

Run the command `sh ./format-files.sh` from the root of this repository to format all files.

### Linux

Install clang-format from your distribution's package manager.

Run the command `sh ./format-files.sh` from the root of this repository to format all files.
