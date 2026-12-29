# What is known about this game

## State

3,391 of 3,407 functions match (562,808 of 570,652 bytes, 98.63 %). `tools/compare.py` and `build/bin/match` both say so, with exit code 0, and `rules` has no [match] finding.

Finished are:

| file | what |
|---|---|
| `src/prog/main.c`, `global.c` | the start of the program, the names of all files on the disc, the modes and going from one to another |
| `src/prog/game.c` | the status of the game that is saved: a new game, the options, how often the player has lost |
| `src/prog/tableiface.c` | what is being played: mode, area, stage, course, both cars with their parts, the result. The menus fill it in, the games ask for it |
| `src/prog/gametable.c`, `arcade.c` | the lists of the cars, colours, areas and courses; a table of all stages of an arcade game |
| `src/prog/menu/4tableif.c` | the menus hand over what the player has chosen, before the first stage and before each further one |
| `src/prog/menu/4nbread.c`, `src/prog/game/3evread.c` | files, scenes and pictures that are read while the program goes on |
| `src/prog/menu/4file.c`, `4mouse.c` | which mode comes after the memory card; a mouse for the menus |
| `src/prog/menu/4ending.c`, `4bdyshow.c` | the films at the end and of the body show |
| `src/prog/menu/4menusel.c` | from the start to the main menu: the maker's logo, the opening film, the title, the demonstration, the menu; menuSel_disp is open |
| `src/prog/menu/4home.c`, `4nameinp.c` | the player's home with his car, and the codes that cheat; the name of his team |
| `src/prog/menu/4areamap.c` | the map of the story: areas, their stages and which of them are open, the friend's words; massageArea_disp is open |
| `src/prog/menu/4carsel.c`, `4custom.c` | the choice of a car; the parts, paint and wheels that are fitted to it |
| `src/prog/menu/4paint.c`, `4loading.c` | the player paints his own picture for the car: pens, lines, boxes, filling, stamps, a window of colours; reads the cars and the place before a game |
| `src/prog/menu/4result.c` | the results of a stage: in the arcade with the question whether to go on, in the story with the fans, the money and the friend's words |
| `src/prog/menu/4tuneshop.c`, `cursor.inc` | the tuning shop: the kinds of parts, trying and buying them, what is for sale |
| `src/prog/3menu/mmenu.c`, `option.c`, `shoplist.c`, `mc_disp.c` | the menu of the arcade, the options, the list of shops, the pictures behind the messages of the memory card |
| `src/prog/4test/4debsel.c`, `4test.c`, `4effect.c`, `4fix_eff.c`, `4sprteff.c` | menus for tests; values, texts and sprites that move or fade by themselves, of which the game uses little |
| `src/prog/monitor.c` | the names of the area and the course that is being played |
| `src/prog/5game/5pthline.c` | the paths of a scene |
| `src/prog/5game/5utils.c`, `5list.c` | the dance's helpers: the largest and smallest of some numbers, the direction of a stick, linked lists |
| `src/prog/5game/5ana.c` | the sticks of a pad as eight directions |
| `src/prog/5game/5anim.c` | reads out of the key frames of an animation how each part of a car moves in it |
| `src/prog/5game/5eval.c` | an audience of ten that votes for a player; the finished game doesn't ask it |
| `src/prog/5game/5dance.c` | the dance: the players with their cars, the sticks, the parts of the cars that lift and turn, the points for it, the steps of the scene |
| `src/prog/5game/5carctl.c` | what a car has done in the dance: hops and steps by its wheels, and their points; the battery, the damage and the passengers. Two functions are open |
| `src/prog/5game/5cartbl.c` | the cars' tables for the dance: animations, effects, special tricks, the buttons that count in each step, the opponents' parts |
| `src/prog/5game/5point.c`, `5sndtbl.c` | the points for each dance step; which of the announcer's sentences belongs to what |
| `src/prog/5game/5bot.c` | the player whom the program plays in the dance |
| `src/prog/5game/5game.c` | the dancing game: the entrance, the rounds, the points for the transform steps, the end, the display. Two functions are open |
| `src/prog/5game/5gametbl.c` | which cars, courses, music and rounds each stage of a game has, and what is drawn by lot |
| `src/prog/5game/5gameview.c` | what the dance shows of the two players' cars, and its cameras |
| `src/prog/5game/5cameffect.c` | the cameras of the special tricks. One function is open |
| `src/prog/5game/5dview.c` | a test of the developers in which the dance's cars and tricks can be looked at |
| `src/prog/game/3effect.c` | effects: fire, smoke, sparks, fireworks, what the crowd does and throws, money, the vibration of the pads |
| `src/prog/game/3stage.c` | what lives on a stage: points where effects begin, animations, the crowd, the lens flare, the announcer |
| `src/prog/game/3sp.c` | effects of a car's special tricks |
| `src/prog/game/3hopgame.c` | the hopping game: its cars, crowd, camera and course |
| `src/prog/game/3playinfo.c` | what the screen shows during a game: time, points, cars, text, help for the buttons, the street map, the pause menu |
| `src/prog/game/camcon.c` | a camera that follows something |
| `src/prog/game/dataman.c` | loads the cars, the stage and its audience behind another scene |
| `src/prog/test/hop_test2.c` | tests of the developers: hopping, effects, a look at a stage |
| `src/prog/test/3lr_car.c` | the model of a car that hops |
| `src/prog/1test/1bs.c`, `1bump.c`, `1damper.c`, `1hydrau.c`, `1tire.c` | tables with the parts of a car: springs, dampers, hydraulics, tyres |
| `src/prog/1test/0esound.c`, `1sound.c` | the sound commands to the I/O processor, and the sound boxes: streams, MIDI and voices |
| `src/prog/1test/1sndsub.c`, `1sndnum.inc` | the sounds of the game: music, effects, voices, and which music a game plays |
| `src/prog/1test/1stream.c`, `1sndtest.c` | the files inside of stream.bin; a test of the sounds |
| `src/prog/1test/1movie.c`, `1xmovie.c` | plays a film: the loop that keeps its parts going, pause and stop |
| `src/prog/1test/1mvread.c`, `1vin.c`, `1video.c` | a film from the disc to the picture decoder, and the thread that decodes it |
| `src/prog/1test/1vout.c`, `1mvdraw.c` | the decoded pictures, and showing them |
| `src/prog/1test/1audio.c` | the sound of a film |
| `src/prog/1test/1mcard.c`, `1mcsub.c` | the commands to the memory card, and the files of the game on it |
| `src/prog/1test/1mcsave.c` | saving, with all that can come up |
| `src/prog/1test/1mcload.c`, `1mcauto.c` | loading, when the player asks for it and at the start of the game |
| `src/prog/1test/1mcfind.c`, `1mcforma.c`, `1mcmkdir.c`, `1mcfile.c`, `1mcnew.c` | the steps of it: looking for files, formatting, making the directory and the files |
| `src/prog/1test/1mcread.c`, `1mcwrite.c` | reading and writing a part of a file on the memory card |
| `src/prog/1test/3gamesv.c`, `3gameld.c`, `3paintsv.c`, `3paintld.c`, `3autold.c` | the screens for that: saving and loading a game and the picture of the mural, and loading by itself at the start |
| `src/prog/1test/1sub.c`, `1qrt.c`, `1kansei.c` | vectors, planes and splines; rotations; moments of inertia |
| `src/prog/1test/1carobj.c` | a car and its physics: setting it up, moving it on by one picture |
| `src/prog/1test/1carbody.c` | the body of a car: from the forces to its movement |
| `src/prog/1test/1carsus.c`, `1cartire.c` | the springs and dampers of a car, and its tyres |
| `src/prog/1test/1carbump.c`, `1cartrac.c` | what hits the ground besides the tyres; the engine's power for each wheel |
| `src/prog/1test/1careng.c`, `1cartran.c`, `1carbrk.c` | the engine, the gears and the brakes of a car |
| `src/prog/1test/1carhand.c`, `1carhyd.c`, `1carpad.c` | the steering, the hydraulics, and the pad that drives them |
| `src/prog/1test/1carkan.c`, `1carpos.c`, `1carang.c` | a car's moments of inertia, where its parts are, and its angles |
| `src/prog/1test/1carimp.c`, `1caradj.c`, `1careff.c` | the forces on a car, the corrections that help the player, the sounds of hits |
| `src/prog/1test/1cartune.c` | what the tuning parts of a car change |
| `src/prog/1test/1carsub.c`, `1carmode.c` | what the rest of the game asks of a car, and its modes |
| `src/prog/1test/1entry.c`, `1carsg.c` | a car that drives by itself along a path; the model of a car |
| `src/prog/1test/1street.c`, `1strmode.c` | the street battle: its mode, and its steps from the scene at the start to the end. The steps that would show the result aren't used |
| `src/prog/1test/1strtbl.c`, `1strmap.c` | the people at the edge of the street and the tricks that they want to see; the map with them |
| `src/prog/1test/1strcam.c`, `1camcar.c` | the camera of the street battles, and the car of its own on which it drives |
| `src/prog/1test/1judge.c`, `1parts.c` | which trick the car has done and what it is worth; how much the people like the car. Two functions are open |
| `src/prog/1test/1strsub.c`, `1telop.c` | the scenes of a street, the people's bubbles; the names of the tricks that run over the screen. One function is open |
| `src/prog/1test/1gallery.c`, `1fan.c` | the people at the edge of the street, how they judge and become fans; the fans of each area, which are saved |
| `src/prog/1test/1ground.c`, `1coli.c` | the ground, a plane; whether a point is inside a square or a triangle |
| `src/prog/1test/1draw.c` | drawing sorted by distance |
| `src/prog/1test/1file.c`, `1string.c`, `1debug.c` | files and streams that are tried until they work; names of files; memory with a message when there is none |
| `src/prog/1test/1test.c`, `1bshow.c`, `1deb.c` | tests of the developer that nothing leads to: two cars on a stage, a film |
| `src/prog/1test/1carpar.c`, `1model.c`, `1mode.c` | tables: the kinds of cars, their measures, and their modes |
| `src/baselib/const.c` | constant vectors |
| `src/baselib/deb/cons.c` | consoles, windows of text for debugging |
| `src/baselib/mdc/pack.c` | files that hold several others |
| `src/baselib/r1/gsmem.c` | who has which part of the graphics synthesizer's memory |
| `src/baselib/r1/dma.c` | the channels of the DMA controller and the interrupts at their end |
| `src/baselib/r1/ipu.c` | films for the picture decoder |
| `src/baselib/r1/vif1.c` | the chain of packets that vector interface 1 draws a picture from |
| `src/baselib/mdc/vu1obj.c` | models as packets for vector unit 1: blending, counting, normals |
| `src/baselib/sysv/sg.c` | scenes: their objects, drawing, animation, events, lights, shadows |
| `src/baselib/sysv/obj3d.c` | the objects of a scene |
| `src/baselib/sysv/alphaobj.c` | transparent objects, sorted by their distance |
| `src/baselib/sysv/shadowmap.c` | shadow maps |
| `src/baselib/sysv/gsad.c` | packets that set registers of the graphics synthesizer |
| `src/baselib/sysv/dmaenv.c` | chains of packets |
| `src/baselib/sysv/framework.c` | the frame of a picture, its buffers, and saving pictures |
| `src/baselib/sysv/gc.c` | the graphics context: screen, lights, camera, frame |
| `src/baselib/sysv/light.c`, `camera.c`, `screen.c`, `fb.c` | the lights, a camera, the settings and the buffers of the screen |
| `src/baselib/sysv/image.c` | images and palettes in groups, their memory on the graphics synthesizer |
| `src/baselib/sysv/sprite.c` | sprites on the screen and in the scene |
| `src/baselib/sysv/fix.c`, `kanji.c` | text: letters of one width, and Japanese characters |
| `src/baselib/sysv/gamecamera.c`, `2_gamecamerasupport.c` | the cameras of the game, and choosing between them |
| `src/baselib/mdc/scn.c` | files with a scene |
| `src/baselib/util/mathu.c`, `glmath.c` | splines, angles, planes and lines; matrices, and cutting off triangles |
| `src/baselib/util/quaternion.c`, `quaternion_p.c` | rotations as quaternions, by value and with pointers |
| `src/baselib/util/continua.c` | gives out pieces of a range of numbers |
| `src/baselib/sys/mem.c`, `event.c` | the memory; events, which are done every frame |
| `src/baselib/io/filesystem.c`, `pc.c` | reading files from the disc or a computer, writing them to a computer |
| `src/baselib/io/pad.c`, `usbmouse.c` | pads and other controllers, mice |
| `src/baselib/mdc/mkf.c` | animations of models from keys |
| `src/baselib/deb/deb.c` | a setting for debugging that nothing reads |
| `src/baselib/util/mathu.h`, `quaternion.h`, `src/baselib/sysv/sg.h` | the inline functions of the original's headers |

## What the executable holds

`SLPS_202.45` has debug info in the form that GCC writes (stabs within .mdebug): types, functions with parameters and locals, the source line of every instruction, and the names of the source files.

- **The game's own code** is 0x2000C8 to 0x28CFE0: 178 C files with functions, 3,407 functions, 570,652 bytes. 14 more files have only variables or nothing at all. They came from two folders: the game, which is `src/prog/` here, and a library of the same company, which the game takes in as `../baselib/`. What the records name above them are the folders of two programmers and is left out here.

| folder | what | files with functions | functions | bytes |
|---|---|---|---|---|
| `prog/` | the start, the tables of the game, its modes | 7 | 147 | 9,952 |
| `prog/1test/` | cars and their physics, street battles, films, sound, the memory card | 79 | 1,356 | 140,408 |
| `prog/test/` | hopping, the model of a car that hops | 2 | 48 | 16,512 |
| `prog/game/` | the hopping game, effects, stages, the player's data | 8 | 235 | 59,832 |
| `prog/3menu/` | menus | 4 | 22 | 7,384 |
| `prog/4test/` | menus for tests, effects of sprites | 5 | 55 | 9,484 |
| `prog/menu/` | menus: the map, the cars, painting, tuning, results | 16 | 459 | 134,480 |
| `prog/5game/` | the dancing game | 17 | 446 | 80,028 |
| `baselib/sysv/` | pictures, sprites, text, models, scenes, cameras | 19 | 321 | 64,656 |
| `baselib/util/` | mathematics | 5 | 80 | 20,412 |
| `baselib/io/` | files, pads, mouse | 4 | 84 | 9,780 |
| `baselib/deb/` | debugging | 2 | 10 | 1,124 |
| `baselib/mdc/` | the formats of models and animations | 4 | 32 | 6,660 |
| `baselib/r1/` | DMA, vector interface 1, the picture decoder | 4 | 89 | 8,764 |
| `baselib/sys/` | memory, events | 2 | 23 | 1,176 |

- **It is C, not C++:** every file is a `.c`, no name is mangled, and each object has `__gnu_compiled_c`.
- **Two sources are included by others:** `prog/1test/1sndnum.inc` by `1sndsub.c`, and `prog/menu/cursor.c`, here `cursor.inc`, by `4tuneshop.c`.
- **Three headers have code:** `baselib/util/mathu.h`, `baselib/util/quaternion.h` and `baselib/sysv/sg.h`, nine inline functions altogether. 27 functions have instructions on lines of these headers. The records don't name inline functions, so the names in `src/` are ours.
- **Left out:** Sony's libraries (their versions stand in the file: 2.4.0 to 2.4.3), newlib and GCC's library behind the game's code. The 13,872 bytes for vector unit 1 are in `vu/`.
- **Texts are Japanese,** in EUC-JP: 357 of the 415 texts with such characters can be read as EUC and hold 3,846 kana; read as Shift-JIS they hold one. The files here are UTF-8, and the tools convert.
- **Types:** 988, and 4,789 of 4,789 checks of sizes and offsets pass with the headers here. `sceVu0FVECTOR`, `sceVu0FMATRIX`, `StVector4`, `StQuat`, `StMatrix`, `StFaceParam` and `StGIFTAG` lie on multiples of 16: copies of them are `ld`/`sd` without the unaligned forms.
- **The date:** ExScreenSave has the text "Nov 12 2002", which is `__DATE__` of its compilation. The disc's date is a day earlier.
- **64 names of functions occur in several files,** most of them in the screens of the memory card, which are built alike (`OpenManager`, `PHASE_START`).

## The compiler

Sony's `ee-gcc` 2.96-ee-001003-1 with its own assembler, `-O2 -G8`.

The evidence is a count. 2,397 functions that a program wrote from the instructions were compiled with each compiler in turn; the more of them come out as in the original, the better it fits. All of them were written before the comparison, with the first compiler of the table as the measure, so small differences between others say little.

| compiler | matching functions of 2,397 |
|---|---|
| **2.96-ee-001003-1** | **1,742** |
| 2.9-991111-01 | 478 |
| 2.9-991111, 2.9-991111a, SN's 2.9-991111b | 477 each |
| 2.9-990721 | 362 |
| 2.95.3-136 | 340 |
| 2.95.2-273a, 2.95.3-114 | 298 each |

| the same compiler with | matching functions |
|---|---|
| the assembler of 2.9-991111-01 or 2.9-991111a | 1,723 |
| the assembler of 2.9-991111 | 1,712 |
| the assembler of 2.9-990721 | 1,708 |
| `-O0` | 0 |
| `-O1` | 313 |
| `-O3` | 1,027 |
| `-G0` | 1,421 |
| `-ffast-math` | 1,737 |
| `-fno-strict-aliasing` | 1,666 |
| `-funroll-loops` | 1,682 |
| `-funsigned-char` | 1,732 |
| `-fno-builtin` | 1,735 |
| `-fno-common` | 1,742 |

- Whatever another assembler or `-ffast-math` gets right, the first line gets right as well.
- **-O2 is the best option in every folder,** counted one by one.
- **-G8:** 4,492 instructions use `$gp`, and there are `.sdata`, `.sbss` and `.lit4`.
- **-fno-common can't be told from the instructions so far.** Both give the same 1,742.
- **The records agree:** `int`'s limits stand in decimal, `long int` has the attribute `@s64` and 24 octal digits, and `.mdebug.eabi64` names the ABI. 2.96 writes them so and none of the 2.9 compilers does. The game's locals stand side by side without the blocks that they belong to, as 2.96 has them.
- **Floats are cut off, not rounded:** 0.1f is 0x3DCCCCCC. 64 of the 265 constants in `.lit4` show it, and the compiler here does the same.
- **The assembler and today's C library:** gas moves overlapping memory with `memcpy()`. The version of glibc for processors with SSSE3 copies from the end, and then a `lui` becomes a second copy of the `lw` behind it, in a few places that depend on what stands in front of them (4 of 2,032 in the machine-made functions). `tools/cc.sh` therefore runs the assembler with `GLIBC_TUNABLES=glibc.cpu.hwcaps=-SSSE3`. With that none of the 2,032 is wrong.

## Accepted forms

`config/accepted.csv` has them function by function, with addresses.

- **Registers of the hardware** (33 functions): the instructions read and write their addresses, 114 places. The names are Sony's, in `include/library.h`.
- **The end of an interrupt handler** (`ExitHandler()`, Sony's macro, `sync.l; ei`): HandlerOfVblank, HandlerOfDmaTransferEnd, fw_vblankHandler, handler_vif0, handler_vif1, handler_gif, handler_fromSpr, handler_toSpr. **`SYNC()`,** our name for a lone `sync.l`: ClearGsMemory, Vif1_forthStop.
- **Assembly:** only `vecDistance()` of `mathu.h`, eleven instructions of vector unit 0 that stand in the same form in 11 functions.
- **`volatile`:** `WritePoint` and `count` of `StVideoOut`. DecCountOfVoSystem loads `count` twice for `if (count > 0) count--;`, and ResetOfVoSystem leaves the slot of its last jump empty.
- **`volatile` for four global variables,** which one part of the program sets while another one works. `isDelay`, `isDelayVu1`: the last picture took too long. `gH_RemainVu1`, `gH_RemainGS`: how late vector unit 1 and the graphics synthesizer were done, set by the handlers of their interrupts. **For the static counters beside them,** the seven of `framework.c` whose names begin with `hv` and `interruptCounter` of `dma.c`. **For `handlerID` of `dma.c`:** none of its loads stands in the slot of a jump. **For `odd_even` of `StFramework`,** which says whether the television shows the even or the odd lines: Framework_getDrawBuff and Framework_getDispBuff leave the slot of the jump to its load empty, and Framework_frameSwap loads all four bytes where half of them would do.

| variable | function | instructions that differ without it |
|---|---|---|
| `isDelay` | EvGomiEnd | 3 of 61: the slot of the jump to its load is empty |
| | Framework_frameEntryJob | 7 of 46 |
| `isDelayVu1` | Framework_frameStart | 2 of 28 |
| `gH_RemainGS` | Framework_frameStart | 4 of 28 |
| | handler_gif | 7 of 18 |
| `gH_RemainVu1` | handler_vif1 | 7 of 18 |
| `interruptCounter` | handler_vif1, handler_gif | 9 of 18 each |
| `handlerID` | Dma_InterruptClose, Dma_InterruptOpen | 10 of 34, 3 of 50 |
| `hvDelayVu1` | Framework_frameStart, Framework_setup | 6 of 28, 2 of 43 |
| `hvDelay` | Framework_frameEntryJob, Framework_setup | 6 of 46, 5 of 43 |
| `hvRemain` | Framework_frameEntryJob | 10 of 46 |
| `hvRemainMax` | Framework_frameEntryJob, Framework_setup | 12 of 46, 3 of 43 |
| `hvStart` | Framework_frameStart | 3 of 28 |
| `hvEnd` | Framework_frameEntryJob | 19 of 46 |
| `hvEndMax` | Framework_setup, Framework_frameEntryJob | 4 of 43, 2 of 46 |
| `odd_even` | Framework_getDrawBuff | 5 of 17 |
| | Framework_getDispBuff | 5 of 12 |
| | Framework_frameSwap | 33 of 131 |

- **A value that nothing reads:** `obj = obj->next;` in front of two `break` in SG_draw_shadowmap_obj. 22 of 81 instructions differ without. SG_draw_shadowmap has the same statement at both places, in front of `continue`.
- **The same in Continua_free:** `oya = NULL;` in front of the third loop, as in front of the first two. The compiler reads the one of two equal variables that is named last, and with it reads `oya` (1 of 81 instructions).
- **And in four functions of `3playinfo.c`:** PF_buttons_same, _mutual, _mutual2 and _mutual3 work out which button is blinking, `active`, as PF_buttons_turn does, but only that one reads it. 22 of 90, 15 of 93, 22 of 107 and 22 of 107 instructions differ without.
- **An empty `if`:** `if (tSysFade.IsBlackFading)` as the first statement of Fade_ReqFadeIn. The address of `tSysFade` is worked out in front of the call of Event_request() and kept over it, on a line of its own that gives no other code; 23 of 39 instructions differ without a statement there. That it was an `if`, and which member it asked, is a guess.
- **Two empty arms of a chain:** gcamsupportCameraMove asks for the camera modes 0, 1, 2 and 3 on lines five apart (283, 288, 293, 298) and has nothing for 1 and 2. 20 of 361 instructions differ without the two tests. Nested tests with `!=` give the same instructions, but not these lines.
- **A call without a prototype:** Vif1_entryObj3D() in AlphaObj_sortdisplay. The function returns nothing, but the instructions behind the call keep away from `$v0`, as if it did (3 of 176), and the records mark the two blocks that call it. `alphaobj.c` therefore hides the prototype of `include/functions.h`.
- **The same for Pad_initPad()** in Pad_portOpenAll (`pad.c`): 3 of 66 instructions differ with a prototype, and the records have a mark for the block of the call. The file defines the function further down.
- **And where only the records show it,** because no instruction depends on it: loading_all_destory() in HopGameCtrl (`3hopgame.c`) and Efx_gameUp() in pause_ctrl (`3playinfo.c`), each the only call in the block that has the mark; sceGsExecStoreImage() and Vif1_draw() in Framework_frameSwap (`framework.c`), the first alone in its block, the second the only one in the function's own block that no unmarked function of the file calls. In hop_job (`hop_test2.c`) it is at least one of UsbMouse_read(), UsbMouse_getParam() and UsbMouse_change_device(); that it was all three, a header that the file didn't include, is a guess.
- **SetBrakeOfCarobj() as well,** in Cars_init and Cars_ex (`4tuneshop.c`): the block of both functions has the mark, and of the two functions that both call, the other one, SetCarModelParameter(), is called by unmarked functions of other files. Nothing else calls SetBrakeOfCarobj().
- **One more without a prototype, seen in the records alone:** ResetCarHydrauLength() in init_carobj (`1carobj.c`): all callers of the function have the mark. This is the likeliest of several explanations: it is the only caller of most of the functions that it calls, and a missing prototype of any of these would explain the mark as well.
- **A macro of ours, `NORMALIZE_RAD()`** (`include/names.h`), brings an angle into the range from -PI to PI. The original has it on one line for each angle, with its argument worked out anew at every place, in six functions; an inline function would do that once and have lines of its own.
- **`MIN()`, `MAX()`, `ROUND_UP()`, `UNCACHED()`** (`include/names.h`) are ours as well. The films come from Sony's sample, and the order of the arguments in `MIN(x, y)`, `(x) > (y) ? (y) : (x)`, shows in the instructions: written the other way round, 2 and 7 of 16 differ in the two functions of `1mvread.c` that have it.
- **`PI`** is our name for 3.1415926f. The original's constants are whole or short parts of it: 36 of the 38 different angles come out to the last bit as `PI / n` or `PI * x`, because this compiler cuts off after every step. Worked out from degrees, `x * PI / 180.0f`, 21 do. The two others are 1 and 0.05 degrees. The physics of a car writes its angles in degrees and works them out in doubles: all of them, the 25 of the table in `1mode.c` included, come out to the last bit as `x * M_PI / 180.0`. So do the angles of the cameras in `1strcam.c`.
- **A counter that gets its 0 twice,** `int cnt = 0;` and again in the head of the `for`: RegardCountIntGroup (7 of 30 instructions differ without the first) and GetMotionPartsToMKF (21 of 233), whose declarations have a line of their own in the records; and in `5dance.c` InquireCarTransformAction2 (27 of 52), Counting_PlayerPts (17 of 70), gameState_gamePlay_PostDo (15 of 64) and TransformAttenuation (10 of 87); GameCarCtrl_CalcDamage (`5carctl.c`, 9 of 89) and Bot_Think_SelectFailOperation (`5bot.c`, 5 of 99).
- **A value that is read from a table and not used,** `bat` in DancePoint_HopMenu_Base (46 of 67 instructions differ without) and DancePoint_TransformMenu_Base (19 of 63), both in `5point.c`. The three functions between them read the same one and use it; here only the 10 is left by which the place in the table was divided.
- **The same statement in both arms** of `if (playerID == 1)` in bot_Init (`5bot.c`): the original loads the 1 and keeps `playerID` up to there; 24 of 43 instructions differ without the question.
- **A parameter taken by hand** in _fprintf (`1file.c`): `ap = (char *) ap + sizeof(long); args[ii] = ((long *) ap)[-1];`. The original adds first and reads behind it; with the compiler's own `va_arg(ap, long)` 15 of 51 instructions differ.
- **Two loops with nothing in them** in TableInterface_CreateGameTable (`tableiface.c`), one in each arm: the original counts up to the number of rounds in one and down from it in the other; 14 and 35 of 58 instructions differ without them.
- **Three loops with nothing in them** at the end of setAddPartsTbl (`4tuneshop.c`), one for each list of parts: the original counts down the number of its entries. 51 of 165 instructions differ without them, 27 or 28 without one of them. What they did with the entries, perhaps print them, is gone.
- **Three empty arms of a `switch`** in PartsChoiceMode_set (`4tuneshop.c`), kHYDRAULICS, kFRONT_CUSTOM and kREAR_CUSTOM: the original jumps through a table for 0 to 14, and with the two arms that do something alone there is none (16 of 66 instructions differ).
- **A value set twice** in Sample_menu_init (`4paint.c`): the original loads the 147 and the address of tSmplPrevCover between the lines of two other structures and stores it only nine lines further down; 25 of 30 instructions differ without the first statement. Which of the two members it set there is a guess.
- **A loop with nothing in it** in CheckCarAction_Rotation (`5carctl.c`): the original counts down from 5; 40 of 147 instructions differ without.
- **One address written in two ways:** BedDance_GameInit reaches everything through `pGameMaster`, only the paths in its loop through `tGameMaster`; the original keeps the address in two registers there, and 8 of 44 instructions differ without.
- **An arm that is never reached,** in ViewAnalogStatus: the lines have room for it, and its three twins show what it was. `"RIGHT"` is a guess.
- **A value that is worked out twice and read once,** `time` in gamectrl_play_5game (`5game.c`): the seconds that are left, on line 1209 as on line 1294. The first one is gone but for the test of its divisor and the address that it read; 31 of 213 instructions differ without.
- **The rest of a division that nothing reads,** `rnd` in Dance_GameCheckMode (`5dview.c`): 6 of 55 instructions differ without.

## Mistakes of the original

- PointLineDistance and dist_line2pnt (`mathu.c`): `sceVu0AddVector(&nearest, &nearest, &pos1)` hands over the address of a parameter that is a pointer already.
- Spline_getValue (`mathu.c`) reads from the structure that has the table's address, not from the table. Nothing calls it.
- qtFromVector and qtFromVectorp (`quaternion.c`, `quaternion_p.c`): `ty + ty` for `ty * ty` in the length of the axis, when the two directions are opposite.
- qtFromAngleAxis and qtFromAngleAxisp multiply by the length of the axis instead of dividing by it. With an axis of the length 1 nobody sees it.
- LightSetting_destroy (`light.c`) frees the packets for vector unit 1 twice.
- FB_create (`fb.c`) clears the third buffer before it sets `IsInit`, and FB_clear does nothing without that.
- Scn_read (`scn.c`) reads 32 bytes more than it allocated: the file's whole size behind its head.
- Continua_freeAll (`continua.c`) goes on with `lnk->tag` after Continua_free() has put `lnk` into the other list.
- Image_allocGsPalette (`image.c`) returns the last of the free places that it found, not the first. The game only asks for one place at a time.
- Image_deleteAll (`image.c`) reads the next group from one that it has just freed.
- ImageTrans_create (`image.c`) compares a size in units of 16 bytes with limits in bytes, and counts the address of the next slice in units of 16 bytes instead of 256. Because of the first mistake there is never a second slice.
- Qfree (`mem.c`): a piece that lies behind all free ones takes the place of the whole list, so what was free before is lost.
- EazyHeap_Top and EazyHeap_Tail (`mem.c`) don't ask whether there is as much left.
- UsbMouse_read (`usbmouse.c`) sets the button of the first mouse, whichever it read, and puts the values of a mouse at the number of mice so far, while everything else goes by their places at the ports.
- Kfa_reset (`mkf.c`) asks whether there are keys for the size before it sets the rotation as well.
- FSsub_buffCopy (`filesystem.c`) subtracts the first part of a file a second time from what is left, and FSsub_readWithBuff takes the length of the last part from the place in the file, where it is always 0. Both do no harm: less than nothing left counts as done, and the buffers have the last part.
- FS_open and FS_openName (`filesystem.c`) don't test for NULL what they get when too many files are open, and wait for ever for a file that doesn't exist.
- PC_BlockRead (`pc.c`) doesn't check whether the file could be opened.
- SG_draw and SG_draw_sel (`sg.c`) take the object by the order of the textures, `texsort_idx[ii]`, but the flags of its scene entry by `ii` itself.
- Obj3D_changeVu1Obj (`obj3d.c`): `if (pointer =! NULL)` sets the pointer to 1. Only EfxStage_setAnim_AA calls the function, and nothing calls that.
- Obj3D_create and Obj3D_createShadowObj use the memory that they get before they test it for NULL, and Obj3D_setFixVal has no `return` at its end.
- DmaEnv_addFlushTex02 (`dmaenv.c`) writes the number of the second register over that of TEXFLUSH, not over that of the first register.
- Vif1_WindowEntry (`vif1.c`) hands over the address of its parameter, not the window's.
- Vif1_Tex2RepeatON and Vif1_Tex2RepeatOFF set the first registers, not the second. Vif1_Tex1LinearON, Vif1_Tex2LinearON and Vif1_Tex2LinearOFF all do what Vif1_Tex1LinearOFF does.
- Framework_setBGCOL (`framework.c`) leaves the red of the first of the two buffers as it was.
- fbsave_start (`framework.c`) doesn't test the new event for NULL.
- EvWazaCtrl (`3sp.c`): no `break` behind case 8, so the manta ray also starts the panda, with no time left.
- MC_randamGood (`3stage.c`): `good_voice[aa & 3]`, although the function goes on only when the lower four bits of `aa` are 0. The other three clips are never played. MC_randamBad has the shift that is missing here.
- EvFlashLauncher and EvDragonLauncher (`3effect.c`), ReqEvAA and ReqHeart (`3stage.c`), ReqEvFukidashi (`3playinfo.c`) don't test the new event for NULL, as all their neighbours do.
- PF_printR (`3playinfo.c`) multiplies the space between the letters by the scale, and PF_print() does it once more. FE_setUV has no `return` at its end.
- Cars_init (`3hopgame.c`) sets the parameters of the first car's entry twice, and those of the second not at all.
- hop_effect_init (`3hopgame.c`) leaves one of the two heights of the last frame as it was.
- carStatusEffect (`3hopgame.c`) asks for the announcer in every frame but the first, after a car has broken down or its battery is empty. The test is the wrong way round.
- LoadData_blockReload (`dataman.c`) frees the files that it wants to read from.
- loader_init (`dataman.c`): when there is no first car to load, it goes on at the wrong step: it reads the second car twice, or waits for that car where it should wait for the stage.
- asyncload_disp (`dataman.c`) looks at the first car's scene to find out whether the second car's is ready.
- SlerpQuaternion (`1qrt.c`) takes the cosine of the angle between two rotations for the angle itself, and the inverse of the second one where its negative was meant.
- MAT_B_Spline1_Tangent (`1sub.c`) has 2.0 where the derivative of MAT_B_Spline1 has -2.0. Nothing uses it.
- GetTireKajyuu (`1cartire.c`) makes the greatest load that a tyre can carry the least one: the comparison is the wrong way round.
- Imp_getCenter4W (`3lr_car.c`) adds up the position of one tyre and the first words of the three others' structures.
- imp_set_Tire_low (`3lr_car.c`) writes one of the two highest tyres over the other instead of exchanging them. Only the lowest one is ever asked for.
- SetSoundMasterVolume (`1sound.c`) hands over the right volume as the left one. All its calls give both the same.
- CloseSndBGM (`1sndsub.c`) closes the music when none is open, too: it compares the number of the file with 0 where -1 stands for none. The files of the music have the numbers 4 to 14.
- SetMovieSndVolume (`1sndsub.c`) divides whole numbers in front of the conversion to float: films would have no sound unless both volumes are at their greatest. Nothing calls it.
- GetScenarioEventStreamNum (`1sndnum.inc`) reads behind the end of the list for the first area, which has one entry instead of five.

- GameTable_GetCarColorIDToCDImage and GameTable_GetCarColorCDImageToID (`gametable.c`) let the number 17 through, although the 17 cars have the numbers 0 to 16.
- GameTable_GetCourseIDToStage (`gametable.c`) subtracts 3 and 4 for the last two areas where 11 and 15 were meant. Nothing reads what becomes of it.
- TableInterface_CarReset (`tableiface.c`) empties the first player's car, whichever it was given.
- nbRead_fileRead, nbReadSg_read and nbReadImage_readToSg (`4nbread.c`) don't test the new event for NULL.
- MouseConditon_read (`4mouse.c`) compares the buttons with its last result, not with their last state, so one that stays down counts as just pressed in every second frame.
- SetupKindRateOfMap (`1strmap.c`) shows the share of the children four times: `cc[0]` in the loop where `cc[ii]` was meant.
- Is2dPointInsideTriangle (`1coli.c`) divides the sum of three corners by 4, and takes y1 from the first number and x2 from the second. Nothing calls it.
- GetNextCirclePosition (`1gallery.c`) makes the ellipse of the fans wider twice, `ScaleX *= 1.2`, where `ScaleZ` was meant once. The scene that uses it isn't shown.
- EngineRpm2EngineTorque (`1careng.c`) allows places up to 26 and 27 in a table of 26 values, so from 12,500 revolutions a minute on it reads behind its end.
- GetFreeModori (`1carhyd.c`) works out how fast an open cylinder comes down from the speed before it, but nothing keeps that speed: it stays at what gravity adds in one cycle.
- CheckLeft (`1carcond.c`) sets the bit of the right side when the left side hops, so CheckTotalTrick() takes every hop of the left side for one of the right.
- ResetRear and ResetRight (`1carcond.c`) begin with the wrong end of the swing: the first hop counts whatever its size.
- MakeCarSquareData (`1carhit.c`) takes another order of the corners for a car that leans by 180 degrees or more. No angle is that large, so a car on its roof keeps the first order.
- ResetHitPower (`1careff.c`) sets only the first four of the 13 corners back to 0.
- SetOmoriKasokudoOfCarobj (`1carsub.c`) works out how fast a passenger's speed changes, but hands over the speed itself. So a passenger pushes the car as long as he moves, not when he starts or stops.
- EmergencyCall (`5utils.c`) waits for a button, but nothing reads the pad in its loop. So a mistake that calls it stops the game for ever, unless circle or select is down already.
- listReverse (`5list.c`) puts the number of the entry that was used last one too high. Nothing calls it.
- ViewAnalogStatus (`5ana.c`) asks for `right` twice where `left` and `right` were meant. Nothing shows its texts.
- LinerPointToPoint (`5anim.c`) subtracts the end from the start, so its point moves away from the end. Nothing calls it.
- GetMotionPartsToMKF (`5anim.c`) compares the last key of an animation with what stands behind it.
- totaly_evalObject_sideRate (`5eval.c`) adds up the same numbers as totaly_evalObject_stressRate(), from which it was copied.
- ScriptParts_AnalyzeTwoProc (`5dance.c`) puts NULL into the list of the scripts that are being played when one of them fails, and the next call reads through it. It returns the last script of the list, failed or not.
- ord_framework (`5dance.c`) has the audience vote and then drops the result; the second player's values are the first one's. The finished game doesn't ask the audience (see above).
- gameState_gameWait (`5dance.c`) clears the damage of one and the same animation again and again. GamePlayer_Reset() has cleared all of them before.
- BedDance_SetPartsDamage (`5dance.c`) sets the damage of the animation that has the player's number. Nothing calls it.
- CalcJumpProof (`5dance.c`) returns no value although it is declared to. Its caller doesn't read one.
- GetEffectCarTable (`5cartbl.c`) looks for a car's effect without an end: for one that isn't in the table it would go on for ever.
- CheckCarAction_Random (`5carctl.c`) compares six directions even when fewer have been written down, so at the beginning of a dance some have no value.
- GameCarCtrl_SetupBattery (`5carctl.c`) adds the first player's battery to the capacity of both cars.
- CreateRandomCourse and CalculateRandomCar (`5gametbl.c`) don't set `count` back to 0 before they look through a list again.
- CheckCarRanking (`5gametbl.c`) reads as many entries from each table as the longest one has.
- `p1final` and `p2final` (`5dview.c`) are arrays without an entry, and something is written into them.
- checkpremain_job (`5dview.c`) switches on the second car's sounds where the first one's were meant.
- DanceCamera_SelectSet (`5gameview.c`) takes `RndGen() & 4` for one of several cameras, which is only ever 0 or 4.
- common_camera_view3 (`5gameview.c`) uses a position that has no value when both keys are at the same time.
- gamectrl_roung_5game_ResetCar (`5game.c`) lets down the second player's rear where the first one's was meant.
- gamectrl_play_5game (`5game.c`) gives the first player, when the program plays him, the buttons of the second.
- CallTransformActuator (`5game.c`) calls Vibe_ctrl() without a prototype, so the strength arrives as a `double` where the function takes a `float`.
- dance_damage_effect (`5game.c`) asks for one rear wheel of the second car and lets the sparks fly at the other.
- name_entry_menu (`4nameinp.c`) ends a name of twelve letters one byte behind its place, in the first byte of `enemy_name`.
- rgbaToPs2Rgba (`4paint.c`) takes the value of a point for its address. Nothing calls it.
- paintTool_init (`4paint.c`) gets four stamps ready, but the table of their pictures has three entries, and three are shown.
- stampWindow_guiPad (`4paint.c`) counts round at 30 although there are 31 stamps. stampWindow_pad(), which runs behind it, puts the number right.
- Caption_Treatment, UndoCap_Treatment, RGBCaption_Treatment, Slid_Window and SlideOut (`4paint.c`) don't test the new event for NULL.
- arcadeResult_disp (`4result.c`) takes `tAResultBg.xx` for `yy` once. Both are 0.
- tuneShop_partsSel (`4tuneshop.c`) asks for part 10 where the wheels were meant. They are part 3; 10 is the step of the shop in which they are chosen. So the colour of the wheels isn't looked up when the player goes to them.
- cameraViewMove (`4tuneshop.c`) works out a distance from x three times instead of x, y and z.
- tuneShop_disp (`4tuneshop.c`) shows the kind at the other end twice when the row of kinds begins anew two places from the middle.
- tuneShop_disp takes the number of lines of a text from the place in the list and the text itself from the part that stands there. In the lists of wheels, colours and pictures these are two different parts.
- StretchCal and ReqCursor (`4tuneshop.c`, `cursor.inc`) don't test the new event for NULL.

## Open

Ten functions don't match yet, and six match with something that isn't certain. All sixteen are in `notes/open/`:

- Framework_ClearFB (`framework.c`, 300 bytes): 4 of 75 instructions differ, the order of three stores.
- setFrameLoadImageTags (`ipu.c`, 616 bytes): 5 of 154 instructions differ, two places on the stack are exchanged. With a value in the inner loop that nothing reads, `jj * mbx + ii`, none differs, but the lines have no room for that statement.
- imp_dd (`3lr_car.c`, 272 bytes): 20 of 72 instructions differ, the registers of the loop. Something without code stood in front of it. A loop that never runs gives the original's instructions, but so do several other things.
- GetMerikomiLength (`1carhit.c`, 332 bytes): 4 of 83 instructions differ, the order in which two values are loaded.
- SetAnalogDigitalMark2 (`5ana.c`, 616 bytes): 26 of 154 instructions differ: a loop whose body left nothing, and a constant that stays in a register. Nothing calls it.
- CheckCarAction_FourHop (`5carctl.c`, 288 bytes): two flags are asked that nothing sets; the code that set them left no instruction. With a guess in its place 4 of 72 instructions differ, without one 36.
- CheckCarAction_SideHop (`5carctl.c`, 412 bytes): it matches when the result of the first call of CarCtrl_GetDebug() goes somewhere, for example `side = CarCtrl_GetDebug();`. What used it can't be seen, probably a message for the developers; without that 5 of 103 instructions differ, two registers that are exchanged.
- GetPointFrontPaint and GetPointRearPaint (`1parts.c`, 52 bytes each): 11 of 13 instructions differ. The original works out the whole address in their table before it reads there, in its 14 other tables it doesn't.
- DrawStreetResult (`1strsub.c`, 64 bytes): 4 of 16 instructions differ, only registers. Nothing calls it.
- menuSel_disp (`4menusel.c`, 636 bytes): the original loads `IsMenuMode` on a line of its own in front of the first loop, and nothing uses it there. With any statement that reads it the function matches as a plain `for`; without one 123 of 159 instructions differ. What it was read for can't be seen.
- massageArea_disp (`4areamap.c`, 688 bytes): 13 of 172 instructions differ, all for the address of one text: the original keeps a part of it in a register of its own, as if it were needed twice.
- gcamBaseCameraSet (`gamecamera.c`, 2,152 bytes): two parts of its place on the stack, 0x140 and 0x240 bytes, have no owner; code that the compiler threw away stood there.
- zoom_front_camera (`5cameffect.c`, 400 bytes) matches when `nowPer` is worked out, compared and changed at the top, although nothing reads it. Three different conditions give the same instructions, so what stood there isn't known; without one 43 of 100 differ.
- gamectrl_intro_5game (`5game.c`, 524 bytes) matches with a division by 120 whose result nothing reads. What was divided can't be seen; without it 7 of 131 instructions differ.
- gamectrl_start_5game (`5game.c`, 440 bytes): the same with a division by 60; without it 6 of 110 instructions differ.

## Records that the source here doesn't have

`tools/records.py` compares the recorded variables and blocks: 3,368 of the 3,391 functions have the same ones. Pack_set, GsMem_reprot_pf and Vif1_debEnvDisp have a mark without a variable in the original: a local that got no register of its own, or something that left no code. In GsMem_reprot_pf it had what GsMem_getUse() returns, and nothing reads it now; in Pack_set two different locals give the same mark, so none stands in the source; Vif1_debEnvDisp is empty, with ten lines in it. In `5dance.c` transform_job4 and ViewDamagetAndBattery are empty, too, and BedDance_GetBattelyLevel, which only returns 0, and BedDance_IsBonus have such a mark; most functions around them begin with `pPlayer`, which is the likeliest here as well. The same mark is in the empty GameCarCtrl_CalcInspecter, in GetOmoriPosition and CheckCarAction_RearHop (`5carctl.c`), CheckDancePermission_PushdownNegative (`5cartbl.c`), Bot_Think_DanceOperation and Bot_Delete (`5bot.c`), CheckCarRanking_HopGame and CreateRandomPic (`5gametbl.c`), test_launch and car_controll_print (`5dview.c`), Sound_Init (`5game.c`), OpenAudio (`1audio.c`). No instruction depends on any of them. help_put and help_put2 (`4test.c`) are empty and have the mark as well: a local that nothing used. In ctmTireSwitch_read (`4tuneshop.c`) it is a copy of one of the two parameters: both give the records and the instructions, so none stands in the source. In Sample_menu (`4paint.c`) it was probably the window that sample_windowSel() returns, which nothing reads.

## A function that depends on what stands in front of it

Vibe_ctrl (`3effect.c`) has two forms, 18 of 41 instructions apart, and this compiler chooses between them by where things lie in its own memory: one more declaration somewhere in the headers can turn it from one to the other, and a second one back. The two forms part in the pass that combines instructions; the steps before it are the same. So when it differs after a change elsewhere, its source isn't wrong. No other wording of the function was found that always gives the original's form.

In `5dance.c` the same happened to the eight small functions that read and set the points of `transDisp`: with `transDisp[playerID].trans_pnt` one or two of the eight always had another form, and which ones changed with every change in front of them. Written as `(transDisp + playerID)->trans_pnt` all eight have the original's form, in each of 16 versions of the file with other text in front. So the source has them like that, and BedDance_Transform_PointInit as well, where 22 of 30 instructions differ otherwise.

And a function further down, BedDance_GetCarAward, had the wrong form until one in front of it, BedDance_BonusTimeCount, was written as its lines show, in two statements; that one had matched before as well. So when such a function differs, those in front of it deserve a second look.

`4areamap.c` has more of them: areaMap_fstMsg, areaMap_sally, areaMap_stageSelPad, getBobFaceID and deb_test change with the number of declarations in front of them. With `tPerm[areaSel].stageMsg_mode[stageSel]` areaMap_stageSelPad matched in 4 of 10 versions of the file and had 5 of 87 other instructions in the rest, this one among them, so it reads `*(tPerm[areaSel].stageMsg_mode + stageSel)`. deb_test matches since areaMap_init is written as its lines show.

In `4paint.c` RGBCaption_Treatment and Ev_RGBCaption_Treatment do it, 8 of 54 and 17 of 83 instructions. No wording was found that always gives the original's form: with `(tSldrCap_Search[btnSldr] + rgbSldr)->yy` in the first both match in 4 of 7 versions of the file, with `tSldrCap_Search[btnSldr][rgbSldr].yy` in 2 of 7, and with that one Ev_RGBCaption_Treatment differs in the file as it is.

`4result.c` and `4tuneshop.c` have some, too. Compiled with 0 to 11 declarations more in front, messageResult_disp matches 8 times (12 of 161 instructions differ otherwise), momentClearStageMapStatus 7 times, gd_result_init 11 times; getEquPartsNb 10 times (4 of 32), tuneShop_stsWndwDisp 9 times (14 of 445), parts_purchase 11 times (11 of 196). In momentClearStageMapStatus the arms of the `switch` end with `return`; with `break` it never matched. In arcadeResult_resGameDisp a place is worked out into a local of its own although the function matches without, because messageResult_disp then differs in each of 7 versions.

`*(list + ii)` in CustomTire_disp and CustomTire_reDef (`4custom.c`) is another matter: with `list[ii]` 44 of 145 and 14 of 73 instructions differ, whatever stands in front of them (7 versions), and as it is they match in each of 7.

## Not checked

- What the original called the locals that its records don't have, and whether they had a block of their own.
- stream_open (`ipu.c`) rounds a size up although it is a multiple of 64 already. That something was rounded there is certain, because the compiler adds 320 and 192 apart (3 of 112 instructions differ with their sum); to which number, and how the 320 are made up, can't be seen.
- Other members of the film code may be `volatile`, too.
- Pad_portOpenAll (`pad.c`) has a loop that runs once, `for (ss = 0; ss < 1; ss++)`. The compiler removed it, but works out the addresses as it does inside a second loop (57 of 66 instructions differ without). Its number may have had a name.
- tuneShop_disp (`4tuneshop.c`) reaches the size and the place of a sign through a local that holds 1, then 0: with the numbers themselves 201 of 852 instructions differ. Whether that was `select_nb`, as here, `num_parts` or `msg_nb` can't be seen; all three give the same code and the same records.
- Nothing here has been run. A source that compiles to the same bytes does what the game does, but what the banners say about it rests on reading.
- Plain Linux without Windows isn't tested.

## Tests of the tools

- **Two comparers:** `tools/compare.py` and `build/bin/match` gave the same verdict on each of 2,799 machine-made functions, of which 2,044 match.
- **Planted mistakes:** `tools/tests/planted.sh` changes one thing at a time in a copy of the project and looks for the right message: 60 cases, all as expected. They cover assembly, code that gives nothing, empty arms, registers, `volatile`, the order of functions and tables, addresses in two halves, texts, tables and variables.
- **Random mistakes:** `build/bin/mutate -n 1 -r 20261227` changed one number, name, operator, label or text in the machine-made functions that match, one at a time. Of 1,525 changes 272 don't compile, and `match` noticed 1,251 of the others. The two that it didn't notice change nothing: a local that its function never reads got another name, and `x >= 0 ? x : 0` became `x >= 1 ? x : 0`.
- **Planted mistakes in the finished source:** `build/bin/mutate -s src` changes one number, name, operator, text or case label in each matching function, in three rounds: 7,877 changes. 1,680 don't compile, and `match` noticed 6,168 of the other 6,197. The 29 that it didn't notice, at 24 places, change nothing: `while (1)` that becomes `while (2)` (11 places); `sizeof(x[0])` that becomes `sizeof(x[1])` (6); an array on the stack that grows within the space that the compiler rounds up to (3); `0x2 | 0x1` that becomes `3 | 0x1`; a `case` that stands beside `default` with the same statements; and the name inside a `sizeof` that becomes another variable's of the same type (2). Because of these the program ends with exit code 1.
- **Changed addresses:** `python tools/tests/pairtest.py` changes the addresses in the matching functions of the original, one at a time: 22,873, of which `tools/compare.py` noticed all but 40. In those 40 the same bytes stand at the other address: 39 are numbers that lie twice beside each other in the small data, one is a text with zeros behind it.
- **`tools/selftest.sh`:** the examples of the project that the tools come from. 248 planted findings of the rule checker and those of the comparer come out as expected (exit code 0).
- **The tables of instructions:** the file has 315 different instruction words of vector unit 0 and for 128 bits, Sony's libraries included. `tools/ee.py` knows 272 of them, and 270 are assembled to the same word again. The other two are `vsqrt` in Sony's libraries, with a field that nothing reads set to 0, where this assembler writes 1; the game's own code has them as this assembler writes them. The 43 that it doesn't know are multiplications and divisions in the second pipeline, which both comparers name (`mult1`, `div1`).
