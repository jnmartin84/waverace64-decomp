# Wave Race 64

A complete matching decompilation of Wave Race 64 (USA, Rev A) for the Nintendo 64. It builds this ROM, byte for byte:

    waverace.us.z64   SHA-1 508dfc2d4caa42b6f6de5263d0aed5e44ac7966a

This repository does not contain the ROM or the game's asset files: textures, models, courses, sounds and music. You need
your own copy of the game to build it. Data that is part of the program itself is in the source as C, such as the riders'
animations and the paths of the camera.

## State

- All of the game's code that was compiled from C is C again, and so are its variables and data.
- Assembly is left only where the original is assembly: the start-up code, the MIO0 unpacker and parts of libultra.
- The asset files are written as C from your ROM during the build, then compiled. The audio banks, the boot code and the
  RSP microcode are copied from the ROM.
- Most functions, variables and struct fields have names. They are not the names the original developers used. The rest
  are still called after their address or offset (`func_`, `D_`, `unk`).

## Building

You need:

- GNU make 4 or newer
- Python 3.9 or newer (no packages)
- binutils for `mips-linux-gnu`
- a C compiler for your computer (`cc`)
- `curl` and an internet connection for the first build

On macOS with Homebrew:

    brew install make mips-linux-gnu-binutils

On Debian or Ubuntu:

    sudo apt install make python3 binutils-mips-linux-gnu gcc curl

Then:

1. Put your ROM in this folder as `waverace.rev1.z64`. It must be the USA Rev A version in big-endian (`.z64`) order, with
   the SHA-1 above.
2. Run `gmake -j8` on macOS, or `make -j8` on Linux.

The first build downloads the original compiler, IDO 5.3, from
[ido-static-recomp](https://github.com/decompals/ido-static-recomp) and checks it. The build ends with `FULL ROM MATCH`
if the result is identical to your ROM.

`make asset-check` (`gmake` on macOS) compares each asset file with the ROM and names the first piece that differs.

## Layout

| Path | What |
| --- | --- |
| `src/main` | the main program: physics, water, riders, courses, sound |
| `src/ovl_A95D0` | the part loaded at start: cameras, menus' shared code, race display |
| `src/ovl_1*` | 19 overlays, one in memory at a time: the screens of the game |
| `src/buffers` | memory outside the program: heaps, frame and depth buffers |
| `src/libultra` | the N64 system library, version 2.0D |
| `include` | headers of the game |
| `assetdefs` | what is where in the asset files: offset, type and name of each piece |
| `asm` | the ROM header, the start-up code and the places of the RSP microcode |
| `tools` | the scripts of the build, and the libultra headers |

Source files are named after their place in the ROM.

## Changing the assets

The build writes the assets to `assets/c`. Edit a file there and run make again. It is written again from the ROM when its
list in `assetdefs` changes, which discards your edits.

## Credits

- [ultralib](https://github.com/decompals/ultralib): the libultra headers and most of the libultra source
- the Mischief Makers decompilation: libultra source for version 2.0D
- [ido-static-recomp](https://github.com/decompals/ido-static-recomp): the compiler
- `tools/n64crc.c` is by Parasyte and spinout, based on uCON64, under the GNU GPL version 2 or later

Wave Race is a trademark of Nintendo. This project is not connected with Nintendo.
