# KlonoaHeroesDensetsuNoStarMedalRecomp

<p align="center"><img src="docs/media/banner.svg" alt="Klonoa Heroes Densetsu no Star Medal Recomp" width="100%"></p>

<p align="center">
  <img alt="original: GBA" src="https://img.shields.io/badge/original-GBA-6552a5?style=flat-square">
  <img alt="target: Windows x64" src="https://img.shields.io/badge/target-Windows%20x64-0078D4?style=flat-square">
  <a href="https://github.com/mstan/gbarecomp"><img alt="framework: GBARecomp" src="https://img.shields.io/badge/framework-GBARecomp-526d85?style=flat-square"></a>
  <a href="LICENSE"><img alt="integration license: PolyForm Noncommercial 1.0.0" src="https://img.shields.io/badge/integration%20license-PolyForm%20Noncommercial%201.0.0-506779?style=flat-square"></a>
  <img alt="status: Bounded verification" src="https://img.shields.io/badge/status-Bounded%20verification-b38a42?style=flat-square">
  <a href="https://github.com/Zaxaerith/KlonoaHeroesDensetsuNoStarMedalRecomp/releases"><img alt="Published release" src="https://img.shields.io/github/v/release/Zaxaerith/KlonoaHeroesDensetsuNoStarMedalRecomp?style=flat-square&amp;include_prereleases"></a>
</p>
<p align="center"><a href="https://github.com/Zaxaerith/KlonoaHeroesDensetsuNoStarMedalRecomp/releases">Releases</a> · <a href="https://github.com/Zaxaerith/KlonoaHeroesDensetsuNoStarMedalRecomp/issues">Issues</a> · <a href="LICENSE">License</a></p>
<p align="center">Unofficial project · Bring your own legally obtained ROM and BIOS · See verified scope below</p>

---

Static GBA recompilation of **Klonoa Heroes: Densetsu no Star Medal (Japan, AK7J)** using [GBARecomp](https://github.com/mstan/gbarecomp) (`v0.4.1`) and [recomp-ui](https://github.com/mstan/recomp-ui).

Supply your own legally obtained Japan cartridge ROM and retail GBA BIOS via the unified `recomp-ui` launcher or CLI. No ROMs, BIOS dumps, saves, or generated C++ files are included in this repository.

## Current Verification Status (M4)

- **Codegen coverage**: `24,520` cartridge functions (`81` ARM / `24,439` Thumb across `16` adaptive shards) + `735` BIOS functions, backed by `9` byte-verified `[[jump_table]]` entries, `1` `[[extra_func]]` callback, and `126` auto-detected jump tables (`2,531` targets) in [game.toml](game.toml).
- **100% Static Execution (`FULLY_STATIC`)**: `0` distinct misses, `0` interpreted guest instructions, and `0` unimplemented opcodes across:
  - Opening movie, title screen, new-game naming/world entry (`3,450` frames)
  - 64 Kbit EEPROM (`8,192` bytes, `EEPROM_V122`) save write (`2,700` frames) & cold-boot Continue reload (`1,260` / `1,700` frames)
  - Stage 1 field exploration and combat actions (`3,600` frames)
  - Windowed audio playback (`300` frames at `~59.9 FPS`, `0.0 ms` audio dry/dropped)
- **ROM-free Setup Pack CI**: [.github/workflows/release.yml](.github/workflows/release.yml) provides manual `workflow_dispatch` builds (`klonoa-heroes-setup-pack-v<version>-windows-x64.zip`).

## Required Private Inputs

| Input | Identity | Bytes | SHA-1 |
| --- | --- | ---: | --- |
| ROM | `Klonoa Heroes - Densetsu no Star Medal (Japan).gba` (`KLONOAHEROES`, `AK7J`/`AF`) | 16,777,216 | `323465c8a36517a1e8b0dde2d500bbcd4c396d4e` |
| BIOS | Retail GBA BIOS | 16,384 | `300c20df6731a33952ded8c436f7f186d25d3492` |

- ROM CRC32: `0xE7EADDCC`
- ROM MD5: `46d2a77e4fd8429e6b7bf79c0679770e`
- ROM SHA-256: `cb3ff23fc56440efa97321a2cb93a87aacf05ae4214527972af3ce0f29834e63`
- Save signature: `EEPROM_V122` at `0x6AB04` (`gbarecomp` `v0.4.1` `EEPROM` / `8192` B, 64 Kbit; native save path: `saves/klonoa_heroes_jp.sav`)

## Repository Layout

- `gbarecomp/` — Pinned GBARecomp submodule (`v0.4.1`, `c1a5fda36fb41c2fcba6c901692006ac69d50555`)
- `recomp-ui/` — Pinned recomp-ui launcher submodule (`70f4e015b434a1b46a657474e207c17c925f5a37`)
- `game.toml` — ROM/BIOS identity, recompiler & runtime config
- `recomp/player.toml` — Path-free runtime defaults (`240×160` native view)
- `src/main.cpp`, `src/game_launcher_boot.cpp` — Thin Win32/SDL2 host & launcher seam
- `src/gen/` — Git-ignored codegen output (`cart/` and `bios/`)
- `tools/` — PowerShell regeneration, build, launch, manual coverage capture, and release audit scripts

## Build & Codegen (Developer)

1. Clone with submodules (`git clone --recurse-submodules ...`).
2. Generate cartridge and BIOS C++ into `src/gen/` with `./tools/regen.ps1` (or `gba_recompile-core.exe`).
3. Configure and build with CMake + Ninja + MinGW-w64 + SDL2 (or `./tools/build-host.ps1`).
4. Launch with `Play.cmd` or `./tools/run-host.ps1` (or select ROM/BIOS directly in the `recomp-ui` launcher).

## Contributing Coverage Captures

Run a normal windowed play session with automatic coverage JSON export to `.tmp/manual_captures/`:

```powershell
.\tools\play_capture.ps1
# Or skip the launcher and launch directly:
.\tools\play_capture.ps1 -NoLauncher -Bios "path\to\gba_bios.bin"
```

After closing the game window, the script prints `self_heal_coverage`, `distinct_misses`, `interpreted_insns`, and `jump_table_candidate_regions` so verified ROM jump tables can be added to `game.toml`.
