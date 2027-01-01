<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/banner-dark.svg">
  <img src="docs/readme/banner-light.svg" alt="LowRider. Japan, 2002. Not all of it left a mark. With the share of its functions and code matched so far." width="100%">
</picture>

<div align="center">

*A byte-matching decompilation of LowRider - Round the World*<br>
*(PlayStation 2, Japan): C that the original compiler turns back*<br>
*into the game's own instructions, function by function.*

</div>

<div align="center">

<sub>[status](docs/status.svg) &nbsp;·&nbsp; [what the code revealed](NOTES.md) &nbsp;·&nbsp; [which C gives which code](docs/idioms.md) &nbsp;·&nbsp; [the source rules](AGENTS.md)</sub>

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-how-it-works-dark.svg">
  <img src="docs/readme/heading-how-it-works-light.svg" alt="How it works" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/how-it-works-dark.svg">
  <img src="docs/readme/how-it-works-light.svg" alt="The source in src/ is compiled again with the original compiler and options, and compared with the original, function by function." width="100%">
</picture>

A byte-matching decompilation of **LowRider - Round the World** for the PlayStation 2, SLPS-20245. The game's executable still has the debug info, so types, names, source files and lines are the originals. It is C, and optimised.

**State: finished but for 16 functions.** 3,391 of the 3,407 functions of the game's own code compile to the original's bytes, 562,808 of 570,652 bytes (98.63 %). The others stand in `notes/open/`, each with what still differs and what was tried:

<details>
<summary><b>The open functions</b></summary>

| Open function | File | Bytes | Differs in | What |
|---|---|---|---|---|
| Framework_ClearFB | `baselib/sysv/framework.c` | 300 | 4 of 75 | the order of three stores |
| setFrameLoadImageTags | `baselib/r1/ipu.c` | 616 | 5 of 154 | two places on the stack that are exchanged |
| gcamBaseCameraSet | `baselib/sysv/gamecamera.c` | 2,152 | 0 of 538 | two parts of its place on the stack, 0x140 and 0x240 bytes, belong to nothing |
| imp_dd | `prog/test/3lr_car.c` | 272 | 20 of 72 | the registers of the loop: something without code stood in front of it, and several kinds of empty loops give all 72 |
| GetMerikomiLength | `prog/1test/1carhit.c` | 332 | 4 of 83 | the order in which two values are loaded |
| GetPointFrontPaint | `prog/1test/1parts.c` | 52 | 11 of 13 | how the address in a table is worked out |
| GetPointRearPaint | `prog/1test/1parts.c` | 52 | 11 of 13 | the same |
| DrawStreetResult | `prog/1test/1strsub.c` | 64 | 4 of 16 | registers. Nothing calls it |
| massageArea_disp | `prog/menu/4areamap.c` | 688 | 13 of 172 | the address of one text |
| menuSel_disp | `prog/menu/4menusel.c` | 636 | 0 of 159 | what a value was read for, in front of the loop, can't be seen |
| SetAnalogDigitalMark2 | `prog/5game/5ana.c` | 616 | 26 of 154 | what a loop did can't be seen, and a constant that stays in a register. Nothing calls it |
| zoom_front_camera | `prog/5game/5cameffect.c` | 400 | 43 of 100 | a condition at the top whose content can't be seen; with a guess there it matches |
| CheckCarAction_FourHop | `prog/5game/5carctl.c` | 288 | 4 of 72 | what sets two flags can't be seen |
| CheckCarAction_SideHop | `prog/5game/5carctl.c` | 412 | 0 of 103 | what the result of one call was used for can't be seen |
| gamectrl_intro_5game | `prog/5game/5game.c` | 524 | 0 of 131 | what was divided by 120 can't be seen |
| gamectrl_start_5game | `prog/5game/5game.c` | 440 | 0 of 110 | what was divided by 60 can't be seen |

</details>

In those with 0 every instruction is the original's, but something in them is a guess or missing: it left so little behind that several different statements give the same code. A function that counts as matched can have such a form, too, where the evidence for it is better: NOTES.md, "Accepted forms", has each of them.

NOTES.md says how the compiler was found, what the executable holds, which odd forms the source has and why, and what is still open.

<a id="setup"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-setup-dark.svg">
  <img src="docs/readme/heading-setup-light.svg" alt="Setup" width="100%">
</picture>

1. Put the game's executable, `SLPS_202.45`, in `orig/` (8,531,514 bytes). SHA-1: `c0e617785a4c70bb963e9aef72b75fb5d94285bc`
2. Unpack Sony's compiler `ee-gcc2.96` (2.96-ee-001003-1) into a folder of its name in WSL, and enter the folder above it as "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL (`WSLENV` can hand it on):

   | File | SHA-1 |
   |---|---|
   | `ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003-1/cc1` | `1b9446aa14d55b70fead3cce70a687aae19d1af5` |
   | `ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003-1/cpp0` | `9e1d5aa11c9fe28d6072b17bc553b396f5063308` |
   | `ee-gcc2.96/ee/bin/as` | `f032e5a5c6ab638897feba07464f326ce094fc77` |
   | `ee-gcc2.96/bin/ee-gcc` | `e30cf1f160769a1724d78e8cc593eaaf188b9a86` |

   The scripts are written for Windows; plain Linux isn't tested. The compiler is a 32-bit program, so WSL has to be able to run those.

   The assembler is an old program that gets a few instructions wrong with today's C library, because it moves overlapping memory with `memcpy()`. `tools/cc.sh` starts it with `GLIBC_TUNABLES=glibc.cpu.hwcaps=-SSSE3`, which cures that; if you start it yourself, do the same.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 4,789 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
5. `python tools/compare.py` must say `3391 of 3407 functions match (562,808 of 570,652 bytes, 98.63%)` and end with exit code 0, and `wsl.exe -e build/bin/rules` must report 0 [match] findings. The 16 functions that are missing are no error; one that differs is.

`extract.py` reads the executable and writes `include/types.h`, `functions.h` and `globals.h` and most tables of `config/` anew. They are here already, so nothing may change.

The texts of the game are Japanese. The files here are UTF-8, and the tools hand them to the compiler in the original's encoding, EUC-JP ("encoding" in `config/toolchain.json`).

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

<a id="working-on-a-function"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-working-dark.svg">
  <img src="docs/readme/heading-working-light.svg" alt="Working on a function" width="100%">
</picture>

```
python tools/show.py Pack_read              # instructions with source lines, variables with registers
python tools/show.py pack.c                 # a file's functions, in order
python tools/texts.py getStringLen          # the texts that a function, or a file, uses
python tools/compare.py --todo 20           # the smallest functions still to do
python tools/compare.py                     # the gate: build what changed and compare everything
python tools/records.py pack.c              # variables and blocks in the debug info, ours against the original's (no file: all of src/)
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match Pack_read                   # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match pack.c                      # one line for each function in the file
build/bin/draft pack.c                      # the variables at the top of a file, with their values
build/bin/near Pack_read                    # near-twins in this game
build/bin/rules                             # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- A name that several files have is written with its file: `match 1mcread.c OpenManager`.
- Below a MATCH, `structure:` means that the bytes are right but the records of the lines suggest another form of source.
- `CONSTANTS`, `ORDER`, `VALUE` and `DECLARE` lines are about the constants and variables of a file as a whole. They count.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares the same static variables. It must also pass the [match] rules (`rules`); until then it stands in `notes/open/`, not in `src/`.

<table>
<tr>
<td>
<details>
<summary><b>The progress map</b></summary>

<img src="docs/status.svg" alt="Progress map" width="780">

<sub>Left: every function in address order; green is matched, yellow-green is open. Right: every source file, sized by its functions, filled from the bottom with its matched share. Grey is assembly in the original, which is counted apart. `python tools/status_chart.py` redraws it from `config/functions.csv` and `notes/open/`. `python tools/progress_report.py FILE` writes an objdiff report for [ByteMatch](https://bytematch.dev); it counts every function, the libraries included.</sub>

<!-- status:figures -->3,391 of 3,407 functions matched (99.53%), 562,808 of 570,652 bytes (98.63%).

<!-- whole:figures -->With the libraries that the program contains: 4,015 of 4,291 functions (93.57%), 656,704 of 748,604 bytes (87.72%). [ByteMatch](https://bytematch.dev/Byrgenwerth-Labs/lowrider-japan-decomp) shows these.

<!-- linked:figures -->Linked: 145 of 178 files, 354,444 of 570,652 bytes (62.11%), come out of the linker as they are in the original, with their constants and variables. [`config/linked.csv`](config/linked.csv) says why the others don't yet: a function is open, or variables stand in another order. `python tools/link.py --write` repeats it, after `tools/compare.py`. What this project doesn't have is known to the linker only by its address.

</details>
<details>
<summary><b>What is missing</b></summary>

The map and the first line of figures count the code of `src/`: 570,652 of the 773,344 bytes of code in the executable (74%). The rest isn't here:

| What | Functions | Bytes | |
|---|---|---|---|
| Libraries that come with the tools: Sony's, the C library, GCC's | 199 | 52,036 | part of every PS2 game |
| Without a name: the space between functions, and small pieces of the libraries |  | 8,296 |  |

The programs for the vector units, 13,872 bytes, are here: 1 file in [`vu/`](vu), in the language of Sony's assembler. `python tools/vu.py check orig/SLPS_202.45 vu` compares them with the original, and all are identical. The figures don't count them.

More of the program's code is in [`named/`](named), compared by the functions' names alone, because it has no debug info or isn't the studio's: those parts of Sony's libraries, of the C library (newlib) and of GCC's own functions that are solved in one of these projects and have exactly the same instructions here (`named/shared/`). Of its 685 functions 624 match (93,896 bytes), with everything they refer to; 61 still differ. `python tools/named.py` compiles and compares them, and [`config/named.csv`](config/named.csv) lists each with its state. These are first versions; the names of types, members, parameters and of some files are ours. The map doesn't count them; the figures with the libraries do. newlib and GCC's library are other people's work under their own licences: `named/shared/newlib/COPYING.NEWLIB`, `named/shared/newlib/COPYING.GCC` and the heads of the files.

[`config/left_out.csv`](config/left_out.csv) names every function of it.

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

</details>
<details>
<summary><b>What counts</b></summary>

3,407 functions, 570,652 bytes, in 178 C files: all of the game's own code. GCC's library, newlib, and Sony's libraries are not among them; `named/` has a part of these. The program of vector unit 1 is in `vu/`.

</details>
<details>
<summary><b>Compiler</b></summary>

| | |
|---|---|
| Compiler and preprocessor | Sony's `ee-gcc` 2.96-ee-001003-1, C |
| Assembler | its own `as` |
| Flags | `-O2 -g -G8` for every file |

</details>
<details>
<summary><b>Layout</b></summary>

| Path | |
|---|---|
| `src/prog/` | the decompiled C of the game, in the original's folders |
| `src/baselib/` | the same of the library that the game is built on, which was compiled along with it |
| `include/types.h`, `functions.h`, `globals.h` | generated from the debug info; don't edit |
| `include/library.h` | what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | names of ours for numbers that several files use |
| `config/functions.csv`, `files.csv`, `headers.csv`, `header_lines.csv`, `variables.csv`, `symbols.csv` | generated by `extract.py` |
| `config/game.json` | the name of the game, and the executable with its SHA-1 |
| `config/statics.csv` | static variables of functions that only the table of symbols has |
| `config/inlines.csv` | which inline function stands on which lines of a header |
| `config/accepted.csv`, `proposed.csv` | places with odd forms: those that are accepted, function by function, and a list for new ones, which is empty |
| `config/original_asm.csv`, `lost_texts.csv` | functions that are assembly in the original, and texts whose code is lost; none in this game |
| `config/toolchain.json` | compiler, flags, the original's folder, the encoding |
| `docs/idioms.md` | which C gives which instructions. The first section is about this game |
| `notes/open/` | the best version of each function that isn't in `src/`, `NAME.c` |
| `NOTES.md` | what is known about the game and the compiler, and what is open |
| `AGENTS.md` | the source rules |

</details>
<details>
<summary><b>Is the comparison to be trusted?</b></summary>

There are two comparers, `tools/compare.py` and `build/bin/match`, written apart from each other. Two programs test them; run `tools/compare.py` first, and one after the other:

```
python tools/tests/pairtest.py              # change addresses in the matching functions of the original, one at a time
wsl.exe -e build/bin/mutate -s src          # plant mistakes in the source, one in each function, three times. Exit code 1: some changes still match
```

NOTES.md, "Tests of the tools", says what came out.

The tools have tests of their own: `bash tools/selftest.sh FOLDER`, in WSL, where FOLDER is that of [Hard Hitter Tennis's decompilation](https://github.com/Byrgenwerth-Labs/hard-hitter-tennis-decomp), the project they come from. They need that game's executable in its `orig/`, and its compiler: `ee-gcc2.96` with the assembler of `ee-gcc2.9-991111`, beside each other.

</details>
<details>
<summary><b>Credits</b></summary>

The tools come from the earlier projects of the same series, [Hard Hitter Tennis](https://github.com/Byrgenwerth-Labs/hard-hitter-tennis-decomp) first.

</details>
<details>
<summary><b>Licence</b></summary>

The project's own work is dedicated to the public domain under [CC0 1.0](LICENSE). That isn't every file: [LICENSE](LICENSE) names what it doesn't cover, among it code and libraries by others, which keep their own licences (some the GNU General Public License), the pictures of this page, and the game itself.

</details>
<details>
<summary><b>Disclaimer</b></summary>

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The texts and tables that stand in the code are here, because the source doesn't match without them. They belong to their owners.
This is an unofficial project, not connected with the game's developer or publisher, or with anybody whose name it uses.

Rights holders who have a concern about this repository can write to the e-mail address on
[the organization's GitHub profile](https://github.com/Byrgenwerth-Labs).

</details>
</td>
</tr>
</table>
