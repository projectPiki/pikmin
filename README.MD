Pikmin  
[![Build Status]][actions] [![Code Progress]][progress] [![Data Progress]][progress] [![Linked Progress]][progress] [![Discord Badge]][discord]
=============

[Build Status]: https://github.com/projectPiki/pikmin/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/projectPiki/pikmin/actions/workflows/build.yml
[Code Progress]: https://decomp.dev/projectPiki/pikmin.svg?mode=shield&measure=code&label=Code&category=all
[Data Progress]: https://decomp.dev/projectPiki/pikmin.svg?mode=shield&measure=data&label=Data&category=all
[Linked Progress]: https://decomp.dev/projectPiki/pikmin.svg?mode=shield&measure=complete_code&label=Linked%20Code&category=all
[Discord Badge]: https://img.shields.io/discord/933849697485983765?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/CWKqYMePX8
[progress]: https://decomp.dev/projectPiki/pikmin

A complete matching decompilation of Pikmin (GameCube, 2001).

Supported versions (100% matching):
- `GPIE01_00`: USA (Rev 0)
- `GPIE01_01`: USA (Rev 1) - Default Version
- `GPIJ01_01`: Japan (Rev 1)
- `GPIJ01_02`: Japan (Rev 2)
- `GPIP01_00`: Europe (Rev 0)

Versions to be worked on (not yet 100%):
- `G98E01_PIKIDEMO`: USA Interactive Multi-Game Demo Disc - January 2002 "zz_PikminDemo-1210.tgc"
- `DPIJ01_PIKIDEMO`: 店頭ゲームデモディスク Oct'2001 (Pikmin Jitsuen-you Sample Disc) "zz_pikmin_game/PikiDemo.tgc"
- `G98P01_PIKIDEMO`: Europe Interactive Multi-Game Demo Disc - May 2002 "zz_PikiDemo.tgc"

Note: this repository contains **no game assets** - an existing copy of the game is required.

Index
-----

- [Dependencies](#dependencies)
  - [Windows](#windows)
  - [macOS](#macos)
  - [Linux](#linux)
- [Building](#building)
- [Diffing](#diffing)
- [Coding Style](#coding-style)

Dependencies
------------

### Windows

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, [objdiff](#diffing) is unable to get filesystem notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
  - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
  - Quick install via pip: `pip install ninja`

### Mac OS

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):

  ```sh
  brew install ninja
  ```

- Install [wine-crossover](https://github.com/Gcenx/homebrew-wine):

  ```sh
  brew install --cask --no-quarantine gcenx/wine/wine-crossover
  ```

After OS upgrades, if macOS complains about `Wine Crossover.app` being unverified, you can unquarantine it using:

```sh
sudo xattr -rd com.apple.quarantine '/Applications/Wine Crossover.app'
```

### Linux

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).
- For non-x86(_64) platforms: Install wine from your package manager.
  - For x86(_64), [wibo](https://github.com/decompals/wibo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

Building
--------

- Clone the repository:

  ```sh
  git clone https://github.com/projectPiki/pikmin.git
  ```

- Copy your game's disc image to `orig/GPIE01_01`. (Or the appropriate version folder.)
  - Supported formats: ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ, TGC
  - After the initial build, the disc image can be deleted to save space.

- Configure:

  ```sh
  python configure.py
  ```

  To use version other than `GPIE01_01`, add `--version`. Add `--help` to see all available options.
- Build:

  ```sh
  ninja
  ```

Diffing
-------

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
