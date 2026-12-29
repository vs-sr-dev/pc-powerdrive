# pc-powerdrive

*Power Drive* (U.S. Gold, 1994/1995), the Amiga CD32 version, on PC: the game's
own 68000 code running on [cd32kit](https://github.com/vs-sr-dev/cd32kit), a
small CD32 written for this. What is known of the disc and of the game's formats
is in [cd32-powerdrive-doc](https://github.com/vs-sr-dev/cd32-powerdrive-doc).

The original program runs as it is on the disc, interpreted: this is not a static
recompilation, and neither the repository nor the program built from it holds any of
the game's code.

## BYOA — Bring Your Own Assets

This repository contains **tools only**. No game data, no executables, no
assets. You need your own original disc, copied to a cue sheet with its one
track (`.bin`).

## Status

The introduction, the five languages, the menus, buying a car, and the first
race, with music and effects. Nobody has played further yet.

What the game keeps in the console's memory would go to `nvram/power-drive.nvr`
beside the program; it has not been seen to write there yet.

## Building and running

cd32kit is a submodule: clone with `--recursive`. With msys2 (ucrt64: `gcc`, `SDL2`):

```sh
./build.sh
build/powerdrive.exe "Power Drive.cue"
```

| CD32 pad | keyboard | controller |
|---|---|---|
| directions | arrows | d-pad, left stick |
| red (chooses, accelerates) | Z | A |
| blue | X | B |
| green, yellow | A, S | X, Y |
| the two shoulders | Q, W | shoulders |
| play | Enter | Start |

F11 or Alt+Enter: full screen. Esc: leave it, or quit.

`--frames N` runs without a window, with `--press`, `--every`, `--wav` and `--ram`
for tests.

## How it is made

AmigaDOS would only read `rboot.bin` somewhere and jump to it with the system
off: that is done here. The other thing replaced is the CD-ROM driver, which is
the one of Universe, Dragonstone and Myth and is in the kit; `rboot.bin` has two
copies, and moves one to `$120000`.

MIT licence.
