# JJFFE — Frontier: First Encounters (ASM → C++17), andyj-patches release

Faithful behavioral reimplementation of the 1996 DOS game **Frontier: First Encounters**
(JJ-patched build) as portable C++17 with an SDL 1.2 backend on Linux.

This is the **andyj-patches** release. It is based on the **asm2cpp** release and adds
AndyJ's FFED3DAJ bug fixes as optional switches in `jjffe.cfg`.

> **WARNING — NOT PLAY-TESTED.** The AndyJ patches are unit-tested in the development
> tree only; none of them has been checked in a running game yet. All patches are OFF by
> default, so an unchanged `jjffe.cfg` plays the original game.

## Quick start

See **[`BUILD.md`](BUILD.md)** for prerequisites, configure/build commands, and the full
CMake options table.

```bash
# Build
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)

# Deploy to your FFE game directory
cp build/ffelnxsdl /path/to/FFE/
cp tools/extract_data.py /path/to/FFE/
cp jjffe.cfg /path/to/FFE/    # controls the AndyJ patches (all off as shipped)

# Extract game data (REQUIRED before first run)
cd /path/to/FFE/
python3 extract_data.py /path/to/nasm-files/

# Run the game
./ffelnxsdl
```

**Note:** This release build does not include tests. You must own a legitimate copy of Frontier: First Encounters and extract the game data using `extract_data.py` before running.

## AndyJ patches

Andy J ("AndyJ") fixed many bugs of the original game in his FFED3DAJ build. This release
re-implements the game-logic fixes of **FFED3DAJ v1.17 beta 4** as 51 switches in the
`[PATCHES]` section of `jjffe.cfg`:

```ini
[PATCHES]
CargoScoopFix=1
```

`Key=1` turns a patch on, `Key=0` (the shipped default for every key) leaves the original
behaviour. At startup the game prints the config file it used and every patch it enabled.

See **[`docs/ANDYJ_PATCHES.md`](docs/ANDYJ_PATCHES.md)** for credits, the full list of
keys, the keys that take a value, where the game looks for `jjffe.cfg`, and the testing
status.

## Docs

| Doc | Role |
|---|---|
| [`BUILD.md`](BUILD.md) | Build instructions + CMake options |
| [`data_blob/README.md`](data_blob/README.md) | Game data extraction instructions |
| [`docs/ANDYJ_PATCHES.md`](docs/ANDYJ_PATCHES.md) | AndyJ patches: credits, all 51 keys, how to enable them |

## Game Data Requirement

**Important:** This project requires game data from the original Frontier: First Encounters (FFE). You must own a legitimate copy of the game.

The `data_blob/` directory contains a README with instructions on how to extract data from your original game files using the provided `tools/extract_data.py` script.

See [data_blob/README.md](data_blob/README.md) for details.

## API Reference

See [`docs/FUNCTION_REFERENCE.md`](docs/FUNCTION_REFERENCE.md) for complete documentation of all 1,700+ ported C++ functions organized by subsystem.
