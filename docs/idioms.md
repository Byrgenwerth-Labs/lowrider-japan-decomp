# What GCC makes of C, and how to read it back

For writing and repairing functions: which C gives which instructions.

**The first section is about this game.** The others come from other games: they tell how to read the code, not what may stand in `src/`. AGENTS.md has this game's rules.

## Found in this game (Sony's 2.96-ee-001003-1, -O2 -G8)

Each with a function that shows it.

### What the records tell

- **Locals stand side by side,** in the order of their declarations and without the blocks that they belong to. A block with a call that has no prototype, or with a static variable, is the only kind that is marked: `{` comes first there, then its variables.
- **A local that the compiler did without isn't recorded,** and neither is one that never left `$v0`.
- **A line record without an instruction behind the last statement of a block,** `946` where the next instruction has 949: the end of a block with declarations of its own (EvGomi, EvBaloonLauncher). `match` compares them: "a declaration in a block of its own".
- **A recorded local that yours has too much, or lacks, shows how it got its value.** A local that is only a copy of something that the compiler has already isn't recorded, although a register holds the value over calls: `smo->make[ii] = Qalloc(size); ... smw = smo->make[ii];` (ShadowMap_init), `pKfa = &mkf->pKfa[ii];` at the top of a loop (SG_get_KfaPos). With `smw = Qalloc(size); smo->make[ii] = smw;`, or with `pKfa` counted along in the head of the `for`, the same instructions come with a record.
- **A load on a line of its own in front of a loop, whose value nothing uses, and the same load once more at the loop's end:** a statement that read the variable and left nothing else, `x = IsMenuMode;`. Without it the compiler takes the loop's addresses out of the loop, and nearly everything differs (menuSel_disp, 123 of 159).
- **Two saved registers exchanged behind a call whose result nothing uses:** the result was used for something that is gone. An assignment that nothing reads shows it, an empty `if` doesn't (CheckCarAction_SideHop, 5 of 103).
- **A mark around nothing** is a local that got no register of its own, more often than a call without a prototype: `int rest = 0x400000 - GsMem_getUse() * 256; return rest;` (GsMem_getRest), where the lines show two statements. ShadowMap_init sets up its two environments in a block each, `StShadowMapMakeEnv *menv = &smo->menv;`, where 42 of 318 instructions differ without the first of the two. `int ret = 0;` that is only returned leaves the same mark (sceUsbMouseRead).
- **Two blocks one after the other, each with a local of the same kind,** instead of one local that is set twice or two at the top of the function: other saved registers in the whole function (AlphaObj_create, `dmap`, 38 of 130).
- **Lines still name the statement of every instruction,** although the instructions of several lines are mixed. An instruction in the slot of a jump can come from the place that is jumped to.
- **A line that several functions share:** an inline function of a header, or a macro.
- **Blocks inside of many loops have no records at all,** neither their variables nor their static ones: an array on the stack that nobody names is declared at the top of the loop's body (GetSquareGroundPosition, `pos` and `vec`), and so is a table that only the symbol table has (`tbl.2`, SquarePosition2AverageNormal; `config/statics.csv`).
- **Which call had no prototype** shows in the callers: a function that another, unmarked function of the same file calls had one. What is left in the marked block is mostly a single call (HopGameCtrl, loading_all_destory(); pause_ctrl, Efx_gameUp()).
- **A lone mark in a function that calls only functions with prototypes and has no static variable:** a pointer into a parameter that the compiler did without, `StArm *arm = imp->arm;` (imp_posture_FSusMax). At the top of a function that has recorded locals, too, the same leaves nothing.
- **Where a length or a pointer is worked out on one line and used on the next,** it had a local, although no record names it. Whether it stood at the top of the function or in its block shows in the marks: PF_ScoreBox has none for its block, so the local stands at the top; stream_open has none either, but a record too many when the local stands there.
- **A call on a line of a header, not only the sums for its arguments:** the inline function makes that call itself. `qtRotateX(q, angle)` is `qtMultiply(q, ...)` (imp_steerMove).

- **A mark `{; }` around a whole function that has `void *Car`:** `StCAROBJ *car = (StCAROBJ *) Car;`, a copy of a parameter that got no register of its own (CarVectorAdjuster and 27 more). Try that before a call without a prototype.
- **A vector on the stack that no record has, in a function without a mark:** it was declared in a loop, or in a block of its own, `{ sceVu0FVECTOR pos; ... }`. At the top of the function it would be recorded (SetupRigidaxleModel; the second block of GetRigidaxleINFO).
- **A loop over two wheels counts down in the original and up in yours, or the other way round:** the index of the rear wheels is a local, `int id = ii + 2;` (GetTarmSusINFO 23 of 52 instructions, SetupRearDamperSisei 6 of 82 without it).
- **A block has a mark when none of its own variables is recorded,** `{; vol; pit }` for a block with `speed` around the block of `vol` and `pit`; a block with one recorded variable has none (ExBumpSound, ExCarHydrau).

### Calls and returns

- **`jal` with the epilogue behind it, as the last thing in a `void` function, instead of `j`:** the source has `return;` behind the call (GsMem_reprot_pf). Without it the last call becomes a jump. An empty `if` around the call or a local that gets its result doesn't do it.
- **`j f`** at the end is `f(x);` in a `void` function and `return f(x);` in the others (Monitor_CurrentAreaName).
- **`jal f` as the last thing of a `void` function, where yours has `j f`:** the function can be left earlier as well. `if (flag == 0) { return; }` at the top in place of an `if` around everything (CustomTire_reCreate, arcadeLvSel2P_pad), or a `return;` as the last statement (debselPop_pad). When only one of several last calls is a `j`, a `return;` stands behind that one (arcadeCarSel2P_pad).
- **`x -= 5; if (x < 0) { x = 0; }` with a global stores it once,** after the test: the compiler drops the first store. So one store for both cases isn't a sign of `x = x - 5 < 0 ? 0 : x - 5` (home_leave_return, goldenCarSel_pad).
- **A structure out of an array:** `memcpy(&a, &b[n], sizeof(a))`; `a = b[n]` gives other registers (golden_carSel_exit, 30 of 71).
- **A structure on the stack that no record has, handed over by its address:** a constant of its type, `qtFromEuler((StVector4) { 0.0f, 0.0f, ev->speed * 0.3f, 1.0f })`. With a local for it 12 of 44 instructions differ (EvFlash).
- **Several ways out with the same statements** are one piece of code, that of the last of them. Written once with a joined condition they differ (EvGomiEnd).
- **An address that a function works out in front of a call and keeps over it, although it is first used behind it:** something in front of the call used the variable and gave no code, such as an `if` with nothing left in it (Fade_ReqFadeIn).
- **`$v1` where `$v0` is free, right behind a call of a `void` function:** the call had no prototype, and the compiler thinks that it returns an `int` (AlphaObj_sortdisplay).
- **`qtMultiply(q, qtMultiply(v, qtConjugate(q)))`:** which of two calls stands inside the other shows in the order of the calls and in the places on the stack (`qtRotateVector` of `quaternion.h`; SG_play_kf, 50 of 194 the other way round).
- **`$a0` that is only handed on, and the first parameter in `$a1`:** the function returns a structure, whose address the caller gives (GetPointPosition, qtConjugate).
- **A call with an address on the stack, then two `ld` and two `sd`:** `imp->ctrl_obj[19]->qrot = qtFromEuler(euler);`. The result goes to the stack first and is copied (imp_setRY). Copies of `StQuat` and `StVector4` are `ld` and `sd`, those of `StVector3` `ldl`, `ldr` and a word (GetPointPosition).
- **A structure as a parameter** comes as an address, and the function copies it to its stack: loads through the register at the start, then everything from the stack (qtConjugate).

### Values, conditions and registers

- **`return (x & 0x100) != 0;`** is `sra; andi`, `if (x & 0x100) { return 1; } return 0;` is `andi; sltu`.
- **`c = x < 30 ? 2 : 1`** and `x >= 30 ? 1 : 2` differ: one is `movz`, the other `movn`.
- **`x >> 1` of a `short` or `u_short`** is one shift by 17, `x / 2` has the correction for negative numbers (Cons_fb_init).
- **4.656613e-10f** is `1.0f / RAND_MAX`, a constant of its own: `rand() * (1.0f / RAND_MAX) * 3.0f` (ReqFire). `(float) rand() / RAND_MAX * 3.0f` is a division by 2147483520.0f here. 1.8626451e-10f is `0.4f / RAND_MAX`, 9.3132252e-11f `0.2f`, 5.5879352e-10f `1.2f`, 1.4901161e-09f `3.2f` (ReqEvGomi).
- **Angles are parts of PI,** cut off after every step: 0.26179937f is `PI / 12.0f`, 0.10471975f `PI / 30.0f`, 0.9424777f `PI * 0.3f`, 0.62831843f `PI * 0.2f`, but 0.6283185f `PI / 5.0f`, 3.1315923f `PI - 0.01f` (EvFlash).
- **A number that is almost a round one,** such as 0.036499996f, was worked out from others. As long as they aren't known, the number stays. -6.7055225e-10f is `0.03f - 0.03` to the last bit: what the cutting off left (ReqLowSmoke).
- **`add.s f0,f0,f0`** is `x * 2.0f` (ReqEvBooing).
- **`(x < 0 ? -x : x)` and `abs(x)`** give the same instructions (EvMoney).
- **`(n - 1) << 2` and `(n - 1) * 4`** differ: `addiu -1; sll 2` against `sll 2; addiu -4` (Vu1obj_getNumVertex).
- **The address of an argument is worked out behind the arithmetic for a later one,** where yours has it in front of the calls for the doubles and keeps it: the later argument was a local, `float rate = mass * 9.80665 * time; sceVu0ScaleVector(vec, power, rate);` (PlusWorldPower2Vector, 13 of 39).
- **`dpcmp; slt v0,zero,v0`** is `if (x > y) { return 1; } return 0;`; `return x > y;` has a `movz` (IsTireSecchi).
- **An angle that is compared with 3.141592653589793 up to four times on one line,** with `x - 0.0 + 0.0` in one arm: `NORMALIZE_RAD(x)` of `names.h` (NormalizeEulerAngle).
- **`dpcmp(x, 0.0)` and in one arm a `dpsub` from 0.0:** `fabs(x)` with a double (Bot_Think_CheckPosture).
- **A dead `li v0,1` in front of a call that both ways reach:** `if (x == 1)` with the same statement in both arms. The compiler joined them after it had given out the registers; `x` keeps its own up to there (bot_Init, 24 of 43).
- **`beq v1,1; bne v1,2` where yours has `addiu -1; sltiu 2`:** a `switch` in which each case has its own `ret = 1; break;`, not an `||` and not `case 1: case 2:` (CheckCarAction_DiagonalHop, 17 of 23). The same makes the table of a `switch` where yours has a chain of questions: cases that are written one by one count one by one (CheckCarAction_FreeStyle, 23 of 36).
- **`x > y` and `y < x` with a conversion on one side** load in another order: `group[i] > best[j]`, not `best[j] < group[i]` (CheckCarAction_ReqMoney, 5 of 170).
- **`slti 22; slti 19` on one value** where yours has one range test, `addiu -19; sltiu 3`: a `switch` with the three cases one below the other, not `if (x >= 19 && x <= 21)`. The code of `default` stands where the source has it, often in front (`5game.c`, `5dview.c`).
- **`lwc1; cvt.s.w` of a whole number from the constant pool:** a local `int hh = 50;` that is used as `-hh * x` behind a place where two ways meet (playerCar_parts_status_view).
- **The same few instructions at the end of both arms, joined by yours:** the statement stands in both arms in the source as well, not once behind them (CalculateRandomCar, 63 of 141).
- **`li v0,1` in the delay slots in front of the function's end, `ld s0` in yours:** `return 1;` in several places: leave the function early with `!=` instead of nesting with `==` (transformresult_up_to_total, 19 of 67).
- **`cvt.s.w; cvt.w.s` of a value from memory** is `(int) (float) x`; look for a sister arm that multiplies in between (DancePoint_HopMenu_Base).
- **2.87979317f and 3.40339184f** are `PI - 15.0f * (PI / 180.0f)` and `PI + 15.0f * (PI / 180.0f)`; `15.0f * PI / 180.0f` and `PI / 12.0f` give another last bit (BedDance_SetBodyPosition).
- **Doubles that are no round numbers:** 12.748644999999996 is `9.80665 * 1.3`, 0.15915494309189532 `1.0 / (M_PI * 2.0)`, 1.5707963267948966 `M_PI / 2.0`. They are cut off like floats (PlusGravity2Vector, CaluculateTireKaiten).
- **`x = a * b * dt` and `kk = b * dt; x = a * kk`** differ, although one factor is the same in two statements: write the product out in each (CaluculateTireKaiten, 25 of 52).
- **The order of the factors shows:** `pointNum * (size / 4)` is `mult a2,a2,v1`, with the factors the other way round `mult a2,v1,a2` (GetPointPosition).
- **`x->num | CONSTANT` with a constant of 64 bits** loads the constant whole. With a macro that shifts and joins its parts, `x->num` as the first of them, the compiler sets bit 15 on its own (GsAD_close).
- **A value that stays in a saved register across calls although it is only loaded and shifted:** a local that was changed in between. `sz = num * 4 + 8; ... sz -= 8;` leaves `num * 4` in its register, and the local's record names another one (Pack_read).
- **`position.x = 0.0f; if (flag) { position.x = ...; }`** has the first store in front of the jump or in its slot. With `else` there are two ways (GetPointPosition).
- **`a = b = c = 0`:** several stores of one value on one line. Written as statements of their own they come in another order (Sprite_setZ).
- **`sqrtf(x)`** is `sqrt.s`, a comparison of the result with itself, and a call of sqrtf() for the case that it isn't a number.
- **`por v0,zero,zero; sq`** is `q->ul128 = 0`.
- **0.1f is 0x3DCCCCCC:** the compiler cuts constants off.

- **Values that are worked out in front of an `if`, on lines behind it:** the first arm of an `if` with `else`. The compiler has moved all of it up, and what is left looks like `if (!flag)` around the second arm (Vif1_WindowSetupInit, `sx` and `sy`; 36 of 67 instructions with a plain `if`).
- **Two stores of one value in the order of their addresses, where two statements give the opposite order:** `pWin->scissor1 = pWin->scissor2 = value;`, or the other way round (Vif1_WindowSetupInit).
- **`addiu a0,s0,192` in a loop behind `addiu s0,v1,320` in front of it, not one sum:** something between the two that gives no code, such as rounding up a number whose low bits are 0 already: `((size + 320 + 63) & ~63) + 192` (stream_open, 3 of 112).
- **`lw; sll 16; sra 16` where `lh` would do:** the variable is `volatile` (Framework_frameSwap, `odd_even`).
- **A value on a line of its own that several statements use, and no record of it:** a local at the top of a block of its own, `{ float scale = angle / sinangle; ... }` (qtLog, qtToAngleAxis, cameraMakeMatrix).
- **`char x[]` with a text of 23 bytes, but no size in the symbol table:** the text stands in braces, `char SsArg[] = { "maxtrack=16\0maxentry=8" };`. Without them the compiler writes `.size` (`main.c`).
- **One `sw` of 0 to an array of `char` in a structure:** `memset(x->name, 0, 4)`. `x->name[0] = '\0'` and strcpy() with an empty text store a byte (GameTitle_Scenario_reset).
- **A constant in a register that no other block uses, in front of a `switch`:** an arm of the `switch` stores the same value in the same place once more. The compiler takes that store out at the very end, when the registers are given out: `x = -1; switch (n) { case 0: default: x = -1; break; ... }` (TitleSaveGame_Convert_SpecialResource_Front, 12 of 20).
- **`xori v1,v1,0` in front of a `movn`, and an address worked out in two steps:** `if (table[i].member != 0) { p = &other[n]; }` (TableInterface_BobCar).
- **An array that is copied and then counted down to -1 with the address running up** (`addiu a0,a0,88` beside `addiu s0,s0,-1; bgez`): an ordinary loop upwards, `for (i = 0; i < 4; i++) { f(&p->table[i]); }`. The compiler counts down when the number itself isn't read (ClearAllTelop).
- **`movn` with a constant that isn't in the source, and `xori v1,v1,0`:** `grp |= 0xF000;` in the last arms of a row of `else if`, not `grp = 0xF000;` (GetGroupWazaBit). The compiler knows that grp is 0 there.
- **An array of 4 or 8 bytes outside of the small data** (`lui`, not `gp`): it was declared without a size, `static short TBL[] = { 0, 4 };` (GetBadFukidashiNum, ExGallery).
- **An address set up in front of a loop and used behind it as well** (`s2` in both): what comes behind the loop stands inside of it, `if (found) { ...; return; }` (GetNextCirclePosition).
- **Counters that differ only in their registers:** the order of the last stores counts too. `a = x; b = y;` and `b = y; a = x;` give other registers in the whole function (SaishuuHanteiGallery).
- **A `float` handed on through a pointer to a function without `cvt`:** the pointer's type names its parameters, `void (*exe)(float);`. The debug info shows only `void (*exe)()`.
- **`sltiu` of an `int` against a small number:** no cast, but the size of the table, `table[n < sizeof(table) / sizeof(table[0]) ? n : sizeof(table) / sizeof(table[0]) - 1]`; sizeof is unsigned. Clamped in a statement of its own the instructions are others (GetPointWheel).
- **`negu` before or after the shift:** `-(n * 8)` shifts first, `-n * 8` turns the sign first (EntryTelop).
- **`bgezl`/`bc1t` around a result of 1 and 0** in place of `slt` or `srl ...,31`: `if (f() < x) { return 1; } return 0;`, not `return f() < x;` (IsGoalStreet).
- **A structure stands on the stack where another one's `(StVector4) { ... }` was built:** both are declared with their values, `StVector4 vdf = (StVector4) { ... }; StVector4 cdf = ...;` (glGetIntersection).
- **The address of the next result is worked out in front of the call before:** one statement, `nq0 = qtLog(nq1 = qtMultiply(qi, q0));`, not two (qtIntermediate).
- **Room on the stack that isn't used again at the end of a function:** the locals have a block that reaches to there (gcamsupportCameraMove). In braces under an `if` in front of it their room would be free again.
- **Room on the stack that no instruction uses:** code that the compiler threw away, such as calls of inline functions under a condition that is never true (gcamBaseCameraSet).
- **Of two variables with the same value the compiler reads the one that is named last in the function** (Continua_free, `lnk` and `oya`).
- **A loop that runs once leaves traces although it is gone:** the address of an array's element is put together from two products, `pp * 1024 + pp * 320` for `pp * 1344`, each in a register of its own, and a constant 0 stands where the index was. `for (ss = 0; ss < 1; ss++)` in Pad_portOpenAll: 57 of 66 instructions without.
- **`xori v1,v1,0` in front of a `movn`:** three `return`, `if (trg & LEFT) { return val - add; } if (trg & RIGHT) { return val + add; } return val;` (Pad_LR). A `val` that is changed and returned once at the end gives neither the `xori` nor a parameter in `$v0`.
- **`a = b = x;` stores `b` first,** and the addresses get their registers in that order. When only the registers of two such stores are exchanged, turn the chain round (FSsub_readWithBuff, 13 of 344).
- **`n = n >= 8 ? n - 8 : n;` and `if (n >= 8) { n -= 8; }`** are different code for a variable in the memory: the first loads and stores it once (`nowbuff`, FSsub_buffCopySub).
- **`bnel v0,zero` with `li v1,1` behind it, then `li v1,2`, and one store for both:** the result went through a local, `ret = f(); if (ret) { x = 1; } else { x = 2; }`. With the call inside the `if` the store stands in both arms (FSsub_readWithBuff).
- **A setting that belongs in front of a loop but is stored in it every time** really stands in the loop, mostly as its last statement: `tPort[port].PortID = port;` (Pad_initPort). A pointer to it that is kept in a register shows it.
- **`*(p + i)` and `p[i]`, or `half = hh >> 1` and the member read again,** can differ in a function with a large loop: the compiler counts the loop's instructions before it decides what to take out of it, and one more or less turns the decision. What then differs lies in front of the loop, two registers that are exchanged (Fix_makeReglist, 5 of 230).
- **A sum of six terms with `|`, whose calls come in an order that no line of source seems to have:** write them in the plain order first. The compiler begins with the last one (sprTrans, `sceVu0ClipScreen()` for the four corners).
- **`ld`/`sd` for a structure of floats, where ours has `ldl`, `ldr`:** the type is aligned to 16 (StFaceParam; ALIGNED in `tools/extract.py`).
- **`x * 2` and `x << 1`** give the same instructions but not always the same records (Framework_runtime_presetTB, `dispheight`).

- **`beq v1,1`, then `slti a2,v1,2; bnez` in front of `beq v1,2`:** the `switch` has a third case below them, `case 0: break;` (ExShiftEffectReset, 12 of 21 without).
- **Two neighbouring cases that are tested one by one** although they do the same: each has the statement of its own. `case 0: case 1: f();` is one test (ExCarHandring, 13 of 31).
- **`andi v1,v1,8; li v0,4; movn a1,v0,v1`, where ours shifts the bit to its place:** the value has another assignment behind an `else if` that asks for the same bit and is never reached (CheckTotalTrick).
- **`dptofp` for each of two products and `add.s` behind them:** each product went into a `float` first (ExDispDakaku, 15 of 58).
- **`add.s` with a negative constant:** `-400.0f + speed * 100.0f`; `speed * 100.0f - 400.0f` is `sub.s` (ExBumpSound).
- **Angles in doubles are degrees:** 0.08726646259971647 is `5.0 * M_PI / 180.0`, and 3.1415926535897922, not quite pi, `180.0 * M_PI / 180.0` (MakeCarSquareData).
- **Two saved registers exchanged, and several pointers and counters set in the arms of a `switch`:** the order of the assignments in one arm decides how long each of them is in use, and with that the registers (ObjectHidden, 16 of 143). The lines of the arms show it.
- **A constant argument is loaded first where yours loads it last, and nothing else differs:** a statement in front of the call belongs behind it. In tuneShop_stsWndwDisp a subtraction stood in the delay slot of a call nine lines before its own (2 of 443).
- **A table's address stays in registers and is read as `lw 8(s2)`, where yours has `lui`/`addiu` anew each time:** the index was a variable that holds a constant, `select_nb = 0; ... tPartsPlate_pos[select_nb].ww` (tuneShop_disp, 201 of 852). The records show the variable, not this use of it.

### When nothing in the source is wrong

- **A function that differs after a change elsewhere in the file or in a header,** and whose own source is the same: this compiler takes some decisions by where things lie in its memory. Vibe_ctrl is one (NOTES.md). Compile with one more declaration at the top of the file: when the function then matches, look for a natural change in front of it (a local that the lines show, a `volatile` that is missing), not in it.
- **`lui at; addiu at; addu a0,at,a0` with the member's offset in the load, in one of several twins that read `array[i].member`,** and in another one after each change of the file: the same chance. `(array + i)->member` always gives the short form, `lui v0; addu v0,v0,a0; lw v0,lo(v0)` (the eight functions for `transDisp` in `5dance.c`). When it stays with one function, the one in front of it may be worded otherwise in the original although it matches: compare its lines (BedDance_BonusTimeCount: `x--; if (x < 0)`, not `x - 1 < 0 ? 0 : x - 1`).

### Loops

- **A jump over the loop's body to its test, `b` in front of the loop, where yours has the test twice:** more than 20 instructions stand between the test and the last `break` in front of the first call. The two `break` in SG_draw_shadowmap_obj have a statement in front of them.
- **`while (1) { if (i >= n) { break; }`** and `while (i < n)` give the same instructions; the lines tell them apart (Vu1obj_getNumVertex).
- **Stores of one constant through an address that runs down,** `sh a0,0(v0); addiu v0,v0,-2`: `for (i = 0; i < 16; i++) { a[i] = -1; }`. The compiler turns a loop round when its order can't be seen. Written downwards 11 of 40 instructions differ (Global_init).
- **A counter that runs down from n - 1 to 0** while an address runs up: `for (i = 0; i < n; i++)`, whose counter is only an index (Cons_init).
- **A loop whose constants are loaded anew in each round** isn't one: a label and `goto retry;` (CalculateRandomColor, 20 of 43).
- **Drawing until something new comes:** `while (1) { x = table[RndGen() % n]; if (last != x) { last = x; break; } }`. With the store behind the loop, or as `do ... while`, 2 to 26 instructions differ (`5gametbl.c`).
- **`li v0,60; beql v0,zero; break 7` and nothing else:** a division whose result nothing reads. The compiler drops the division but not the test of a divisor that it doesn't see in time (gamectrl_play_5game, 31 of 213).
- **`move s0,s2` in front of a loop, where `s2` holds the 0 of another variable and yours has `move s0,zero`:** the counter was 0 already and gets it again: `int cnt = 0;` at the top and `for (cnt = 0; ...)` (nine functions of the dance, RegardCountIntGroup, 7 of 30).
- **A loop that counts down although its counter is used in the body, and `addiu s1,s1,16` beside it:** the use was `offset + jj * 16` with a local `u_int offset = 0;` outside of the loop. The compiler makes a counter of its own out of that but not out of `jj * 16` alone, and then turns the loop round (SetPacketOfTexturImage, 41 to 68 of 223 without).
- **`dsll32 s4,a3,0` in front of a loop and `dsrl32 a2,s4,0` in it, with 0 in `a3`:** a `u_int` local with 0 that is handed over as an `unsigned long` (the same function).
- **A second copy of a structure's address in the loop,** although a pointer to it is at hand: there the source names the variable itself, `&tGameMaster.gameView.campath[i]` next to `pGameMaster->` (BedDance_GameInit, 8 of 44).
- **`addiu s3,s0,8` for the address of an array in a structure:** `x = p->a[i]`; through a pointer, `t = &p->a[i]; x = *t;`, the address isn't split (switch_job, 17 of 46).
- **All addresses of a loop from one register, `12(s0)`, `140(s0)`, where yours has one for each member:** `p = &array[i];` as the first statement (Bot_ThinkStop, 34 of 43).
- **Two flags that the function sets to 0 and asks for at its end, and yours leaves out:** something set them that the compiler dropped later, for example behind a loop that never runs. What it was can't be seen (CheckCarAction_FourHop).
- **`for (p = a; *p; p = next)` against the same step at the end of a `while`:** the copy for the next round stands in the slot of the test, and the registers of the whole function change with it (Cons_put).
- **Four `nop` in a short loop** are the assembler's.
- **The base of a loop's addresses is the whole structure,** `move s3,s0` with `0x244(s3)`, `0x270(s3)` and `s3 += 0x90`, where ours begins at a member (`addiu s3,s0,0x260`): the loop sets a pointer first, `tire = &imp->tire[ii];`, and uses only that. No record shows it (imp_setTireMoment, 88 of 127 without).
- **Which pointers a loop sets has to be tried one by one:** in a loop over two arrays of structures mostly one of them has a pointer and the other hasn't. GetTireKajyuu matches with `StCARSUS *sus = &Car->SUS[ii];` alone, 31 of 71 instructions differ without it, 5 with a second one for the tyres. A difference of one register in front of the loop is a sign, too (GetBodyEdgeInfo).
- **The registers of a loop are set behind the last call in front of it, and are those of values that are no longer needed,** where ours sets others at the top of the function: something in front of the loop began a new block and left no code, such as a loop that never runs (imp_dd, `notes/open/`).

### Memory

- **Shorts that are read from a file's head in one go, before the first of them is stored:** members of a structure. Read through a `short *`, each load waits for the store before it (stream_open, 21 of 112).
- **A member that is loaded again right behind its test,** or an empty slot behind a jump next to a store: `volatile` (DecCountOfVoSystem, ResetOfVoSystem).
- **An empty slot behind a jump, although the place that it goes to begins with a load:** the variable that is loaded is `volatile` (EvGomiEnd, `isDelay`, 3 of 61).
- **A local whose place on the stack lies behind the results of calls** that return structures is declared in a block behind them. At the top of the function 75 of 169 instructions differ (EvGomi, `mat`).
- **A local with an initialiser** is copied from the constants: `StVector4 upv = { 0.0f, 1.0f, 0.0f, 1.0f };` (cam_head2pos).
- **memset() of 16 bytes, one store, and a copy to another place:** `sceVu0FVECTOR vec = { 0.0f, sus->MountToTireLenLIM };`. The value is read through a pointer, so the compiler builds the array aside first (GetTireLowerPosition). With values from registers it is built in place (GetSanjiSplinePosition).
- **`ldl`/`ldr` in a copy from a constant array, with other values loaded between the copies:** `tire->speed = *(StVector4 *) fvZero;`. With memcpy() the compiler does all the copies first (Tire_init, 43 of 59).
- **The same in a copy to a local matrix whose address stays in a register:** a pointer without an alignment, `float (*dst)[4] = mat; memcpy(dst, f(), sizeof(mat));`. The array itself or a `sceVu0FVECTOR *` has one and gives `ld`/`sd` (turn2obj, 63 of 144).

## From an adventure game of 2002 (Sony's 2.9-991111-01, -O1)

Each with a function that shows it.

### How -O1 looks

- **The statements stand in the source's order,** and a function begins with all its `sd` in a row. A value is only kept for the next statement as long as no label or call comes between.
- **The line of a function's last brace** is recorded behind its last instruction, where the next function begins.
- **A delay slot often has the first instruction of the place that is jumped to,** and the jump goes one instruction further: `$v0 = i*2` in front of a loop and again at its end is one statement at its top.
- **`(x + 63) / 64`** is `addiu; bltz; addiu`, `x < c ? x : c` is `slt; bnel; move` or `movz`.

### Conditions and results

- **`jal` and the epilogue behind it where `j` was expected:** two conditions, of which the first is an early `return;` and the second an `if` around the rest (vib_update). With both as an `if`, or both as a `return`, the compiler jumps to the last call.
- **`li t1,31; move a0,t1; movn a0,a2,a2; andi v0,a3,4; movn t1,a0,v0`** is `int cs = (f & 0x04) && l ? l : 31;`: two conditions joined by `&&`. With one `?:` inside the other, or with a local for the inner value, the registers differ (STR_udec2str).
- **Two tests of a loop in one order on the way in and in the other at its end:** the loop's head has both, and the body begins with an exit of its own, which has the next line number (STR_udec2str, `for (; n && cs; ...) { if (!n) { break; }`).
- **Two saved registers the other way round through a whole function,** a parameter and the local that has the same value: an early `return 0;` instead of an `if` around everything (PICT_draw).
- **A loop over a list that ends with 0:** `for (i = 0; i < 4 && (n = mater[m].rcp[i][0]) != 0; i++)`. With `if (n == 0) { break; }` in the body 4 of 176 instructions of MMIX1_updatetext differ.
- **`slti v0,i,4; beqz; bltz i`** is `switch (i) { case 0: case 1: case 2: case 3: ...; default: ... }`. `i < 4 && i >= 0` becomes a single `sltiu` (SPUL_draw).
- **A way out of an `int` function that leaves `$v0` as it was:** a bare `return;` (SND_updobjsfx_fake, 13 of 74 with `return 0;`).
- **Two registers the other way round behind an `if` whose arms end alike:** the last statement stands in each arm, not once behind the `if`. The compiler puts the two together (x_get_object, 6 of 32 with `s->reg = (INT32) p;` once).
- **A limit differs although its macro is right:** the order of the two arguments. `MAX(ap->crh, h >> 3)` matches in _setcell, with `h >> 3` in front 2 to 10 of 160 instructions differ.
- **`andi v0,v0,0x4000; sltu v1,zero,v0`** is an `if` with `t = 1;` in one arm and `t = 0;` in the other. `(x & 0x4000) != 0` and `? 1 : 0` give `srl; andi 1` (RenderEngine_set_material).
- **`mov.s $f2,$f0; abs.s $f0,$f0` and `$f2` in a division behind it:** the variable was replaced by its own size, and the source works the difference out again: `d = f - n; if ((d = FABS(d)) > x) { y = 192.0f / (f - n);` (RenderEngine_set_state).
- **`sll a3,a3,3; addiu a3,a3,-864`:** the sum was multiplied before the last constant was taken off, `(mt->cury * 22 + 9) * 8 - 117 * 8` (BKFY_draw). `(mt->cury * 22 - 108) * 8` takes it off first, 4 of 112 differ.

### Variables and addresses

- **`andi v0,v0,0xff` behind `lbu v0`,** or a byte that is loaded again right behind the store of the same value: the member is `volatile` (is_dma_busy, reset_dma_queue). So is one whose load at the target of a loop's branch isn't taken into the empty slot of the branch (MOV_kill).
- **`addiu v0,v0,-16; subu v0,v0,a0`** is `x - (n + 16)`, and the other order `x - n - 16` (_Z_Realloc).
- **Two counters of a loop with their registers exchanged:** one of them gets its 0 in the head of the `for`, not in front of the calls before it (MOV_draw, `for (i = 0, k = 0; ...)`).
- **A load that nothing uses, alone on its source line:** a value that the next statement replaces. The load only stays when the expression has a condition, such as `x & 16 ? 16 - (x & 15) : x & 15` (MTES_draw).
- **`lh` of a global that is an `int`, into `$t0` or `$t1` while `$v0` and `$v1` are free:** assembly inside the function, not C (mainloop).
- **`mov.s $f12` in front of the `move` of the pointers:** the `float` is the first parameter (f_sincos). The registers don't show the order of the parameters, but the order of the loads does.
- **`args[-4]`** of a table of words is `addiu a1,a1,-32768; lw 32752(a1)`. It is an ordinary index, and `args[-1]` alone stays `lw -4(a1)`.
- **An address that is loaded in front of everything else, although it is used last:** a local got it first (PICT_kill, `ml`).
- **`max = min = s->r`** loads once and copies; the order of the two doesn't show in the instructions.
- **A float that keeps `$f7` or higher although `$f0` is free:** it lives across a macro that uses `$f0` to `$f5`, so the calculation in front of the macro and the one behind it are one expression, over two source lines (follow_camera, `forceMag = (...) * 2.5f + V3D_DOT(...) * 0.5f / l;`).
- **A local that no record has and that is only seen in the order:** `d = V3D_DOT(up, &vz);` on one line and `-d` on the next (CAM_look_at, 2 of 122 without).
- **Constants that are loaded again at each use, though a saved register would hold them:** locals that both arms of an `if` set to the same number. The compiler puts the number back in at every use, so nothing records them (R12BAR_draw, where the bar, the highlight and the label begin: 116 of 215 instructions differ with the numbers written out).
- **Two constants that a loop chooses between are loaded in the loop, behind the other arguments of the call:** locals that got their numbers in their declarations outside (MRCLS_draw, `curcol` and `strcol`: 45 of 342 without). With the numbers in the call the compiler moves them in front of the loop.
- **`move s2,a0; move s1,s2` in a function that takes `menu` and copies it to `mt`:** another declaration that uses the next parameter stands behind `mt` (SELL1_draw, MRCLI_draw: 3 of 60 without). When `mt = menu` is all, the two become one register, and the copy moves into the slot of the first branch.
- **`lui; ori; or a2,a0,s5` although the value of `$s5` is known, where ours has the finished number:** the constant is a local (`UINT32 cl00 = 0x32B419;`) that no record has, because it got no register. In SPUL_draw 325 of 838 instructions differ with the numbers written out. A gap in the recorded names, there `cl20` to `cl31`, points at such locals.
- **A sum of floats whose bracket is worked out in another register than the result:** `x = a->x + (b->x + c->x) * 0.5f`, not `(b->x + c->x) * 0.5f + a->x` (SND_updobjsfx, SND_updobjvox: 18 instructions).
- **`*(t->permf + (gid >> 3))` isn't `t->permf[gid >> 3]`:** the second works out the index first. 14 functions of `sndctrl.c` differ with it.
- **An address that stands twice among the operands of an assembly macro counts twice** when the compiler gives out the registers. So `V3D_ADD(&v, &v, &u)` and `V3D_ADD2(&v, &u)` have the same instructions with other registers (warp_loop, 9 of 212).
- **One `nop` too many in front of a jump back, and nothing else differs:** the assembler, not the source. It depends on everything that stands in front in the file; `python tools/nops.py FILE NAME` shows the place (x_copy_camera).
- **`lq` and `sq` that always take the same registers,** while other variables sit in higher ones although these are free, are assembly inside the function (clip_poly, render_poly, RenderEngine_set_material). A gap in the line numbers behind them, or an address that is worked out between two loads, shows how far it goes. A structure that is copied in C gives `ldl, ldr` or `ld`.
- **An assembly loop may change a register that it only has as an input.** render_billboard_group matches that way, and differs in 9 of 93 instructions when the pointer is an output, too.
- **Four stores on one source line, the first by the whole address and the others by the address of the member's start:** a macro that takes a pointer to the structure, written with commas: `((c)->r = (red), (c)->g = (green), ...)`. The members written out differ in 19 of 366 instructions, and with `do { } while (0)` around them 7 of 40 (RenderEngine_remove_light).
- **A call whose result is the argument of a call on a later line** had a local, although no record shows it (`tag_size`, RenderSubModel). With both on one line there was none.
- **Functions with an `inline` that nothing asks for:** their order in the file stays right, but their jump tables come out at the end (`txs.c`).

## From a football game of 2002 (SN's 2.9-991111b, -O2)

Each with a function that shows it.

### Conditions and results

- **`if (bad) { ...; return a; } return b;` against `if (good) { return b; } ...; return a;`:** the same code but for one instruction. When the original loads the upper half of an address twice, once behind a
  jump and once again in front of the code that needs it, the test for the bad case came first (GetTextAddr).
- **`if (x == 0) { return 0; }` gives `return x`:** the compiler returns the register that it has just tested. `return Btns & 8;` behind `if ((Btns & 8) == 0)` is `return 0;` (Func_GroupCSelectedTeam).
- **`x == 0 ? 0 : f(x)` in a `return`** and two `return` statements differ in where the first value is loaded.

- **`c = a < b ? p : q;`** stores once behind the two arms, `if` and `else` store twice (ActOnDDMInternal).
- **`x = x + 20 < 0 ? 0 : x + 20 > 100 ? 100 : x + 20;`** compares again and again, and `x` is set once: a macro around an expression with the variable itself (DoButton, LIMIT_PERCENT).
- **The comparisons of a `switch`** come from its groups of labels. Two groups with the same body, each with its own `break`, aren't one group (GetVarsFromMI, `case 66:`).

### Variables and addresses

- **`static T *const xU = UNCACHED(&x);`** puts the pointer into the constants, and each use is the address itself (DoDot).
- **A waiting loop that loads its variable on every pass,** with the upper half of the address outside: the variable is `volatile` (DoMessageBox, Abort).
- **Sums with a constant** stand as in the source: `h - 2 + x` and `x + h - 2` give different code (DrawDDMElement).

### Numbers

- **`abs(x)`** is `bltzl x,+1; negu x,x`: always the C library's name, never `x < 0 ? -x : x` (FindDistance, bar_top).
- **A `short` that is counted or worked out** is cut with `sll 16; sra 16` where its value is used. `x * 65536 - 0x10000 < 0` in a machine reading is a test of the `short` that was just counted down:
  `Scroll--; if (Scroll < 0)` (Func_ScrollSelectedUp). A loop with a `short` counter counts in steps of 65,536.
- **`x / 2` of a `short`:** `srl` by 31 of the value moved up by 16, an addition, `sra` by 1 (FindDistance).
- **64 bits:** `long` is 64 bits wide. `ld`/`sd` on a global mean `long` (xvball); a `lw` from a `long` is one that was cut to an `int`, for `abs()` for example (bar_top).
- **`fptodp`, `dpmul`, `dpadd`, `dptofp`** are the compiler's own functions for `double`: a constant without an `f` in the source (`x * 0.7`). `__muldi3` is the product of two `long`.
- **`x + 0x20000000`** with a constant address is the UNCACHED() macro of include/library.h; `| 0x20000000` on a pointer is written out.

### What the records tell

- **An empty block** where ours has none has two common reasons. When a call and the test of its result have different source lines, it was a local that lives only in the call's register, so the records lost it:
  `Btns = GetHotspotButtons();` and then `if (Btns & 1)` (Func_TeamAKeeper; the type counts, `short` or `int` instead of `long` changes the code). When everything is on one line, the original mostly called a
  function without a prototype: the compiler then declares it in the block of the call (Init_M_MN0, Init_A_MN13, main). The code is the same with one, so the source has the prototype and not the block.
- **`match -l NAME` after a match:** `structure:` lines say where the recorded lines suggest another form: an early `return` or `continue`, a value that is set before the condition, `else { if`. They are nearly
  always right.
- **Tables behind the functions:** the menus' tables stand at the end of their files. Texts stand in the order in which the file uses them, so a table in the wrong place moves the others.

## From another game of 2002 (SN's 2.9-991111b, -O2 -ffast-math: the same compiler)

Each with a function of that game that shows it.

### What the records tell

- **A local without a record:** the result of a call that is used at once stays in the call's own value, so the name is gone (`safe` in Mem_NewHeap, `mode` in Snd_StreamGetMode). A pointer that a loop turns into a counter of addresses is gone as well (`pHeap` in Mem_Term). Both are real locals: declare them, with `// our name`.
- **An extra block in our records** means that such a local was declared too far inside: in Mem_Term and Mem_LogHeap it belongs to the top of the function.
- **An inline function of a header** is a block with its parameters, and its lines have the header's name. `float` in the records is `float` in the source, not `f32`.

### Statements and their order

- **`Vec3_Scale(&v, -1.0f); v.y = 0.0f;`** and the two the other way round differ: a component that is overwritten later leaves its multiplication away (Anim_MoveToOrigin).
- **A constant that is worked into others:** `u32 maxBlk = 5000;` at the declaration, then `gMemStart += maxBlk * sizeof(...)`. With the assignment further down, 31 of 88 instructions have other registers (Mem_NewHeap).
- **`if (lp != count) { return lp; }` first,** instead of `if (lp == count) { ... }` around the rest: the returned value is in its register before the jump (Mem_NewLogItem).
- **`(n - 1) - (lp + 1)`** isn't the same as `n - (lp + 2)`: the first adds 2 to lp and subtracts once, the second subtracts twice (Mem_DefragHeap).

### Loops and jumps

- **The code for "found" stands behind the `return` for "not found":** a `goto` out of the loop (Mem_Malloc). With `break` and a second test 39 of 78 instructions differ.
- **A jump back without a loop:** an expression with the loop's variable is worked out in front of the label, but one that depends on that isn't. With `do { } while` it is moved out, too (Mem_DefragHeap).
- **`*(m44->f + *p_ct++)`** adds the index to the address, `m44->f[*p_ct++]` the other way round (GetCofactorDeterminant).

### Calls

- **A float in an ordinary register, as a double** (`ori a0,zero,0xffc0; dsll32 a0,a0,14` is 1.0): the file had seen no prototype of the function (LightEffect). NOTES.md lists the functions.
- **A `j` at the end of a function** is a call as its last statement.

### Constants

- `0.06355562f` is `1000.0f / 15734.25f` and `0.064f` is `1000.0f / 15625.0f`: the thousandths of a second that a line of the picture takes, NTSC and PAL (Timer_Init).
- `9.5873799242852573e-05` is 2 pi / 65536, `10430.378350470453` is 65536 / 2 pi (Trig_Init).
- `-ffast-math` turns a division by a constant into a multiplication.

## Found in XGIII (SN's 2.9-991111b, -O2 -ffast-math: the same compiler)

A function that shows the point is named in brackets.

### What the records tell

- **What isn't recorded:** a local that got no register, because it was folded into an expression, has no record at all (XGRA's compiler lists it with "-"). `match` still finds it: `checksum = ResCalcChecksum(...); if (checksum != ...)` has one
  line record more than the call inside the `if`, and the note says "a statement of its own inside this condition" (ResFixupRBF). A u8 local for a u8 member leaves none, a u32 local does (RiderStatsRandomiseBikes).
- **A pointer to a global structure at the top of a function, without a record,** `sFrontEndClass *pFEVar = &gFrontEndVar;`, is the commonest one. It decides registers in the whole function: FERender (1,203 instructions) had 63 that differed with `gFrontEndVar.x`,
  and none with the pointer. Its signs: `lui; addiu` of the address again and again in front of its uses (direct accesses are `lui; lw %lo(gX+12)`), all saved registers taken, a member loaded at the end of several arms (FontRender, WorldRender, LoadSaveAutoLoadGameConfig).
- A local that copies a global which the function has loaded already has no record, though it has a register: `s32 numDynamic = gNumExtents;` behind a line with the same global (OC_MergeSortStaticObjectsWithDynamics). Its line stays free in the records.
- A pointer to a part of a structure that is set just in front of the loop that uses it leaves no record either; set further up it has one (SkeletonCreate, FETaskRaceResultTop: `addiu s3,s2,16` in front of the first loop).
- **A function can begin with the line of the brace that ends the one before it.** That is the compiler's doing, not a statement; `match` leaves it out.
- **The line of an inline function's `{`** is where its parameters are loaded. A single line of a header in front of a function is that, not a function of its own.
- **An empty block `{ }`** is an inline function without parameters or with constant ones (XTimeBarStart), or a local that vanished. All blocks of a stretch without a jump are gathered at its start, and only the first keep their lines: count the blocks,
  not the lines (GameLoop has 32 such calls). A block around part of a function is recorded when it declares something, even without a register.
- **An empty inline function without a parameter** leaves an operation in the compiler that changes registers; with a constant argument it leaves none (XTimeBarStart takes a number).
- Line numbers in brackets in a listing (`|10500 [10497]`) belong to statements whose instructions carry another line. They give the order of the statements (FEProcessEntryPointsOnceBuilt).
- **A line without code between two others** is a statement whose code is gone. Before you invent one, look for a recorded local without a second use: `o` in VfxScreenFX was used once more in the fog, and 79 differing instructions became 0.
- An inline function's parameter of type `short` that gets the result of another inline function is recorded twice (NowLoadingStart). One that is declared as `u8` or `u16` and called with it isn't inlined at all: a copy of the function
  stands at the end of each file that calls it (CycleApplyVibration).

### Inline functions, loops and jumps

- **`static inline` on a prototype changes nothing at `-O2` except that the function is inlined.** A static function that stands at its own place in the file and is called was not `inline` (MemFragBlockCreate).
- **Loops built with goto.** A loop that tries again after an error, with the way out in its middle, is `tryAgain: ... goto loaded; retry: ... goto tryAgain; loaded:` when the code behind the loop stands after the retry code and the counters are in the
  frame. `for (;;)` with `break` moves the retry code to the front (ResLoadBlock). A search that starts over with a backward `goto` is right twice more: `while (true)` with `continue` differs in 93 of 179 and 43 of 112 instructions (FEProcessMenuLink, FEProcessMenuPress).
- **`move v0,a2; beqz v0; addiu a2,-1`** is `while (i--)`. `retries = 3; while (retries-- && !found)` works out its first test at compile time: `li s2,2` in front of the loop (LoadSaveCheckFreeSpaceOnCards).
- `while (p) { ...; p = next; }` that ends with `bnez next; move p,next` is `do { ... } while ((p = next) != NULL);` inside `if (p)` (VfxLvlTerm).
- **A counter set in its declaration and again in the `for`** (`s32 i = 0; ... for (i = 0; ...)`) moves registers, addresses and places on the stack; many functions have it (Trigger_LoadTriggers, WeaponAI_CalcGlobals, OC_Bike_Bike_Collide2, CycleKill).
- **An expression loaded once in front of a loop and again at its end, while the way in jumps over the second load:** a statement in front of the loop has the same expression (WorldRender), even one whose value is never read. Its load can stand in the slot of the jump into the loop (PlayerWepControl).
- **A comparison worked out ahead in a loop, where the original doesn't:** the compiler only does that while every way leads to the test. A condition in front of it stops it, even one that never holds and leaves no code (readMpeg).
- **The whole test of a loop in front of it, though the counter is 0** (`move a2,a0; slt v0,a2,a3`): the 0 comes from another local that gets a second value later, such as the result: `s32 ival = 0; ... ival = lapTime; return ival;` (ScriptFnBikeTotalTime).
- **A counter that the original keeps beside an offset, and ours turns into the offset:** a test of the counter stood in the loop (AINodeDetect).
- **Equal ends of arms are one:** several `Free(); goto retry;` become one copy at the last place, and the others jump there. Write each of them out. The line numbers show how many statements each arm has (VfxRenderer_Lightning).
- **`return false;` once at the end, against one in the arm,** decides how a branch far away is written (OC_Trigger_Box_Camera_Collide). Which of several equal ones survives depends on `if (x != y) { return false; }` against the other way round (FMReadDirectConcurrent).
- **A void function whose last call is a `jal` and not a jump `j`:** a statement without code follows it, or the function has a `return;` further up: `if (!f()) { return; }` (WeaponAI_Controller, UpdateInputs, FEProcessSpecialsOnceBuilt),
  or the result was looked at: a `switch` over it whose cases left nothing (CardInit; `case 0:` alone isn't enough).
- **Two cases with the same code:** `case A: x = 1; break; case B: x = 1; break;` compares A and B one by one, `case A: case B:` makes a range of them (CardGetStatus). `a == 0 || a == 1` becomes a range test, two `if`s don't (GetCameraNum).
- **Empty cases show:** `case 2: break;` gives `beq 1; slti 2; bnez 0` (OC_WorldDetectObj), an empty last case makes the table longer (FETaskMemCard), and `case 2: case 3: case 4: default:` leaves its labels in the line numbers (AINodeDetect).
- **A switch around switches:** the outer value is tested first, each inner one has its own jump table, and equal texts are shared between them (ResInit).
- `if (cond) { f = 1; } else { f = 0; }` gives `li v0,1; movn v0,zero,v1`; `f = !cond` gives `sltiu`, the arms the other way round `xori` (WorldRender, WeaponAffectPods). `(x & 2) != 0` is `sra; andi 1`, the `if` with 1 and 0 `andi 2; sltu` (GfxP2_TexExt).
- A constant that is loaded again although an earlier comparison has it: a label stands between, because the arms are the other way round (LoadSaveProcess).
- **A value that is tested and used again after a `return`** is a local: `link = p->links[i]; if (link != 255) { f(q[link]); return true; }` (FEProcessMenuLink).

### Values and registers

- **MAX(a, b) isn't MAX(b, a).** `sltu v0,A,B; movz B,A,v0` is `A >= B ? A : B`, so `MAX(A, B)` (ResLoadBlock). For a u8 only `MAX(0, x)` keeps its branch (FETaskShop). `f = x; if (f < 0.0f) { f = 0.0f; }` keeps its jump, `MAX(f, 0.0f)` is `max.s` (VfxUpdate).
  A maximum with `__a` and `__b` in the records is MAXF, one without them MAX.
- **`== 1` and `& 1`:** `xori v0,v0,1; movz` compares the whole word, `andi v0,v0,1; movn` tests the bit (ResLoadBlock).
- **The order of a sum with a constant shows in the source and decides registers:** `a * 2 + 9 + b` gives `a*2 + (b + 9)`, `a * 2 + b + 9` gives `(a*2 + b) + 9` (FontCountPrimsExact); `-128 - shadow + player * 128` against `player * 128 - 128 - shadow` changed 88 of 189
  instructions (FECheatProcess); `length - 1 - time` is `addiu time,1; subu` (SkelAnimGetPlaybackTime). `a + i * 16` against `i * 16 + a`: the order of `addu`'s operands (setLoadImageTagsGeneral).
- **Which part of a sum is worked out in front of a call** shows where the source splits it: `t = timer + n / 2; timer = t + rand() % n;` (XGSfxTriggerPlay). `-(F() + 100)` against `-F() - 100`: the order of `addiu` and `negu`.
- **Floats:** `x.a = d.a * (speed * 1.6f)` is multiplied as `(d.a * 1.6f) * speed`. Where the original does the bracket first, it was a value of its own (WeaponWobbleBike). `-f * ((n - 1.0f) * 0.5f)` and the same without the inner bracket differ (CycleShadowRender);
  `speed * speed * a * b * c` depends on the order of the factors (UpdateVelocity). `x += cond ? a : b;` adds in the slot of a likely branch, `if`/`else` doesn't (FrontEndProcess). `a < b` against `b > a` with a load on each side decides registers far away (XGSfxEnginePlay).
- **A division whose only trace is a line record and a load one step late** stands twice in the source: each keeps its check for a divisor of 0 until late (SfxBatchPreProcess).
- **A constant that the original loads twice where ours shares it:** a local set in front of the loop, which gets no register and no record (`dwADSR = 36;` in SfxBatchPreProcess). A constant whose line is earlier than its use: a local such as
  `size = regs + 2` that folds (XRenderStateSetupForPipeline).
- **A variable that is set to a constant first loses priority for its register,** but only if that is its first assignment in the text, and not when a comparison with it follows before the next jump. `if (j >= numDynamic)` right behind `j = 0` and `if (numDynamic <= 0)` are both a
  `bgtz`, but 37 of 109 instructions differ, by registers (OC_MergeSortStaticObjectsWithDynamics). An operand that is used once more, even without code, gains some.
- **`n += 1024;` between two uses against `n + 1024`** (VfxLockonRender), `n += 2` against `n = i + 2` on a global (OC_AddObjectExtentsToOverlapList): which copies the compiler keeps.
- **`if (p == 0) { v = a; } else { v = b; }`** stops the compiler from using values again that `v = b; if (v == 0) { v = a; }` lets it use (FMProcessQueue, SetDolbyVolume). `if (n != 1 || c != 0) { if (n != 1 || c != 1) {` as two nested ifs is no range check (FMBuildFileCacheList).
- **`w / 64` against `w >> 6`** for a u16: only the first lets a value that a switch had loaded be used again (STXConstructDaemon).
- **`0x6C000000 | (x | 0x8000)`** keeps x's register, `x | 0x6C008000` loads x again behind it (DMAAdd). An argument that is a constant through an inline function orders a chain of ORs differently than the plain number (`TexLog2(128)` against 7 in VfxLvlInit).
- Colours: `(a << 24) | (r << 16) | (g << 8) | b` is `or`, with `+` `addu`; the menus have both. `(s32) ((c >> 16) & 0xFF)` loads bytes for the middle parts and shifts the word for the outer ones (FontRenderChar). `(p->rgba[i] >> 8) & 0xFF` in a loop is `lbu 1(ptr)`
  with a pointer of its own (DMAPolySend).
- `f32 diff = a - b; return *(int *) &diff;` is `sub.s; mfc1` as an int (OC_CompareExtents). `lw v0` of a float as a result is `return *(s32 *) &p->fov;` (the functions for scripts).
- **int to float** is `mtc1; nop; cvt.s.w`: the nop is the assembler's. `fptodp` twice and `dpcmp; dpsub` with 0 is `sqrt(...)` and `fabs(...)` of a float (CameraForceLookAtWithHandShakeAngles).

### Memory and addresses

- **An address in a loop** is worked out again in the loop when no register is left (`lui a0,gFMVar; addiu a0,a0,gFMVar` in FMRead): that isn't a second statement.
- **`lui; addiu %lo(gX); lw 16(reg)` where ours has `lui; lw %lo(gX+16)`:** the compiler folds the address only if it is used once, so there is a second use of gX, maybe one that vanished (FESetFont). A second register for the same address (`move s1,s0`) inside one
  stretch without a jump: a test with two arms stood there (FEProcessEntryPointsOnceBuilt).
- **`&gHudVar.bEnabled` as a condition** (`lui; addiu; beqz`) is `if (gHudVar.bEnabled)` with an array: always true, a mistake of the original (WeaponControlHeatseeker).
- **Several stores of one value in an odd order are a chain:** `a[0] = a[1] = a[2] = 32.0f;` stores 0, 2, 1, and `p[0] = p[2] = x;` 0, 2; single statements in rising order come out as 2, 0, 1 (HudRenderWeaponIcons). `a = b = c = 0` stores a, c, b (VfxAddNew).
  `p->a = g.b = value;` stores into g.b first (FETaskOptionDolby). `p->list[0] = p->list[1] = v;` loads the pointer once and a `+= 2` behind it again (CycleShadowRender).
- **The same store through another pointer type:** when the original loads a member again only behind some of the stores, those have the member's type and the others don't. `*(T **) &p` made 53 differing instructions 0 (ColX_PointersFixup).
  A store through `*(u32 *) &p[2]` isn't one to an element of an array, `((u32 *) p)[2]` is: loads of globals move over the second only (TRdr_VUShape).
- **A parameter that gets another value further down** (`pVerts = verts;`) keeps loads and stores through it in order (DMAHUDSetSprite).
- **A matrix copied with `ldl/ldr/sdl/sdr`** is `memcpy(pData, m, sizeof(m))` with a `u32 *`; the pointer's type sets the alignment. A float that travels with `lw` and `sw` into such a list is a `memcpy` of 4 bytes (XRenderObject).
- `ld` of 64 bits on two neighbouring u32 members is `a == 0 && b == 0`, or `a || b` (OC_WorldDetectBike, XRenderObject). `p->MaskA | (u64) p->MaskB << 32` explains an `lwu` (SfxBatchPostProcess).
- `sVec3 min = { expr, expr, expr };` with values that aren't constant makes a temporary and copies it (OC_WorldDetectStaticBike). `s32 pos[2] = { 0 };` calls memset at its place among the declarations (FERaceReward).
- **A constant vector is multiplied out** when Vec3_Set stands directly in front of Vec3_MulMat (Rdr_SetupCamera has both forms).
- Locals in the block of an `if` and in a nameless block of a `case` take different places on the stack: places are used again only for the second (VfxAttachThisPos).
- **The slot of a branch stays empty though the load at its target could go there:** the member may be `volatile`. A cast as a probe tells at once (FETaskVolumeBGM).
- `gCycleVar.pCycles[i]->x` read again at each use, against a pointer that is set once: count the loads of the list (VfxBrakeLights, WeaponControlDisruptor).
- A parameter on the stack that is read with `lhu` or `lbu` is recorded as `int`, as it is passed, but its type is u16 or u8 (CardCreateIconHeader).
- **GCSE** moves a comparison that is needed on two ways to the earlier one.
- **A loop of few instructions gets a `nop` more** in front of its branch (against a fault of the processor). The compiler counts an `__asm__` as one instruction, whatever its text has: DISABLE_INTERRUPTS needs its `nop` as a statement of its own (setD3_CHCR).
- **Uses inside `do { ... } while (0)` count double,** which can turn a pair of registers round, but such a loop also aligns the next label to 8 bytes: look for the `nop` before you believe in a macro.
- **The compiler's own dumps** (`-da`) answer most riddles about registers: refs and life of each register (`.greg`), "redundant" and "copying" places (`.gcse`), the type class behind each `mem` (`.combine`).

## From XGRA (USA) (SN's 2.95.3-114, -O2 -ffast-math)

A function of this game that shows the point is named in brackets.

### What the records tell

- **The line numbers are nearly a transcript.** `show.py` prints them for each instruction, also in headers. A line without code only stays in the records if a block starts or ends behind it, or if a line between it and the next
  one had a record as well; so `[4219]` in front of 4223 can mean that a statement stood there whose code went elsewhere (`bStarting = 1;` in a delay slot, SoundProcessTrigger).
- **An inlined function is a block with its parameters.** The records list the locals of an inlined function in reverse at depth 1 and as declared at depth 2; its parameters the other way round. Without such a block the
  original wrote the member directly: `&gXG4CameraVar.XG4Camera[ct].pos`, not XG4CameraGetPos(ct), and the loop's registers differ (WeaponControlNuke).
- **A block without variables** is a local that the compiler removed, not a call without a prototype: `s32 pad = pParams->uParameters.scInt[0]; F(pad);` (ScriptFnFeckSetActivePad).
- **Locals that leave no record at all:** one that only holds a constant, a pointer that the loop optimiser replaces, a copy of a global's address, a register local whose address is taken. They still count: see "Locals without a record".
- A function's own block ends before the epilogue when it has a `return;` in the middle, and at its end when it hasn't (AnimObjRenderXG).
- A `static` that the code no longer uses has a record. `match` says `static X: missing`; it belongs into the function.
- The place of a global's record among the functions is its place in the file when it has a value. One without a value comes at the end.

### Declarations that change the code

- **A small array of another file that is reached with `lui`/`addiu`** was declared without a size in the original's header: `UNSIZED` in `tools/extract.py` (gInputPadMapping). A small scalar of the same file reached through `$gp` has a
  value, `int x = 0;`; without one it is common and takes `lui`.
- **`extern const` outside the file that sets it:** the bound of `for (i = 0; i < gPlayerVar.numPlayers; i++)` is read once although the loop calls functions (PickupProcessAll). `CONST_ELSEWHERE` in `tools/extract.py`.
- **The return type of a library function:** `$v0` is free behind the call only when it is `void` (sceGsSetDefDBuff, mpegStrPlay). SplineGetPosVel returns a `bool`; with `void` the next register is another one (CountDownRender).
- FLT_MAX is a constant of the compiler's own in `.sdata`, loaded with `lui; lwc1` (XAI_ModifyILTs). `ffff7f7f` in a listing is that, not a global without a name.

### Floating point under -ffast-math

- `sqrtf` and `fabsf` are single instructions; `sinf`, `cosf`, `atanf` are calls. MIN and MAX of floats become `min.s` and `max.s` by themselves (XG4ColSphereCast). MINF and MAXF, which are assembly, stood only where the records
  have `__result`, `__a` and `__b` (ControlsDampedInput).
- **Products with a constant are regrouped:** `x * 0.05f * (20.0f - y)` becomes `x * (0.05f * (20.0f - y))`, `a * (b * 15000.0f)` becomes `a * 15000 * b`. Where the original multiplies as written, the first product or the constant was in a
  local of its own: `speed = a * 225.0f; x = speed * b;` (Criteria_Update), `f32 camScale = 15000.0f;` (WeatherRainBlobControl). `a / 5.0f * c` keeps its order, `a * (c * 0.2f)` doesn't.
- `x / const` is `x * (1 / const)`. Odd factors read back: 58.823524 is `/ 0.017f`, 0.00392157 `/ 255.0f`, 0.0009765625 `/ 1024.0f`. 0x3c8efa35 is the literal 0.017453292f; `DEG2RAD(1.0f)` is one bit more (XRotate). A literal such as
  0.008333333f is the original's own when `1.0f / 120.0f` comes out one bit higher (XG4CameraParticleClip).
- **Sums and products keep the order they are written in**: the left operand is the left register of the original's `add.s` or `mul.s`. When only registers differ in vector code, exchange the operands first: `Vec3_Add(&a, &a, &b)` against
  `Vec3_Add(&a, &b, &a)` (XG4CameraFollowBikePredict), `a + b * i` against `b * i + a` (XEffectsDepthOfField). `-5.0f + x` is an `add.s`, `x - 5.0f` a `sub.s` (ObjectBikeSmallSetup).
- **Comparisons:** `if (d > max) { continue; }` is `c.olt max,d`, a nested `if` `c.ole`. `if (!(a < b))` becomes `b <= a`: when the original has `c.olt.s` and jumps over an assignment, the source had an empty branch for `a < b` and the
  assignment in its `else` (ParticleSystemUpdateGeneric). `a >= b` and `b <= a` load in another order (CardSlotCheckFreeSpace).
- `-(f32) F() * 0.001f` is `cvt, neg.s, mul.s`; `-F() * 0.001f` a `negu` in front of the `cvt` (WeatherRainCloudControl). `f = (f32) i + (f32) F();` adds floats where `i + F()` adds integers (WeaponControlLev_Gunturret).

### Integers

- `addu v0,v0,s1; andi v0,v0,0xffff` in front of a `return` of a u16: the sum went into a u32 local first (RandomGetRange2).
- A division by a constant with the check `beql c,zero; break 7` needs no local for the divisor: the plain literal gives it too (WeatherWhiteoutFade).
- `time = n + time % n;` is `addu time,n,rest`; in two statements it is `addu time,rest,n` (AnimOutputFrame). `t - (x - 400)` becomes `t + 400 - x`; written like that it becomes `(t - x) + 400` (WeatherRainCloudControl).
- `slt` between a u32 count and a s32 counter: the count is cast, `ct < (s32) gCycleVar.numCycles` (WeaponControlCannon).
- A chain of ORs takes its constant where the source has it: `t1 | t2 | t3 | 0x10001 | (x << 4)` (XRenderObject). `(u64) (u32) (a | b) << 32` for a packet word; without the `(u32)` two registers change places.
- `(x & 2) == 0` as a value is `sra; xori; andi 1`.

### Conditions, jumps and equal ends

- **Equal ends of two arms are merged, but only after scheduling.** Signs that a statement stood in both arms: code behind the `if` doesn't mix with it (WeaponControlHeatseeker); a member is stored and loaded again in the very next
  instruction (XAIGetStartGrid_t_Pos); a constant sits in a saved register outside a loop although it is used once (XReportTimeBars). `if (a) { p->h = h = 512.0f; } else { p->h = h = 480.0f; }` (DaveWeatherSetupCameraMatrix).
- `bnez x,L; b end; L:` for an early return: it had a statement that was deleted late, a store of a value the member already has: `if (!p) { v->num = 0; return; }` (PickupInit).
- **Inline functions with a condition:** `return p ? a : b;` and `if (!p) { return b; } return a;` both end as one `movn`, but only the second hides the values from the statements before it (CycleGetInput, XG4CameraGameloopUpdate).
  `if (x >= 10 && x <= 25) { return true; } return false;` is `li 1; sltu; movn`, `return x >= 10 && x <= 25;` a `sltiu` (PhysicsApplyModifiers).
- `beq 1; bnez end` in place of `beqz; beq 1`: a third `case` with only `break` (XG4CameraRaceover). A `beq` for each of several cases in place of `sltiu`: each case had its own copy of the statements (WeatherRainSetup).
- A `switch` loads its constant first, an `if` doesn't (SoundWeaponSubSetupRocket).
- A dead `li v0,1`, or a load without a branch, is an `if`/`else` with two equal arms (FogControlUpdate).
- Three compares without a branch are an inline check whose result nothing uses (Mat33_IsUnit, PhysicsInitCycle).

### Loops

- Moved out of a loop, or not: the loop optimiser counts instructions, before equal ends are merged and dead code is gone. A constant that is hoisted only on your side means that the original's loop was larger: the same statement in both arms
  (XAIWeaponBikeTargets), or locals that are set to 0 and never read (SoundProcessTrigger).
- A pointer to the element: `p = &table[n]; p->a = ...` against `table[n].a = ...` differ in the base that the loop pointer gets (TriggersFogDefault). Constants in registers in front of the loop, one address register with `+0` offsets, or a loop
  that ends in `slt` on the address, all point to a pointer local (MpegPlayAllTextures).
- `return;` in place of `break;` at the end of a `for` body leaves the test at the end; with `break` the loop is turned (Col_TriArrayOBBHierIntersect). An endless loop that is entered in its middle is `for (;;)`, not `while (1)` (XAISplineAdjustT).
- A counter over two arrays with different first index: `for (n = 255; n < 319; n++) { a[n]; b[n - 255]; }` counts down over two pointers; `a[255 + n]; b[n]` doesn't (SndKickTheIOP).
- Moving an array by one element: `memcpy(&a[i], &a[i + 1], sizeof(...))` and `a[i] = a[i + 1];` give different loops (WeaponElectricalUpdateBike). For single structures, too, `memcpy` gives other registers than `=` (ControlsGetControls).
- Two loads in a loop that ends in `while (*p != -1)`: a do-while with `x = *p++;` (XG4ColFindPolysApproxInBoxEx).
- Empty loops of five `nop`: the loop is there, what it did in a debug build isn't.

### Locals without a record

- **A class pointer** (`sWorldRenderClass *pWorldRender = &gWorldRender;`): a `lui` on a line among the declarations, and an address register that only some of the accesses share (WorldRenderProcess). Whether `gPSysClass.x` or `pPSysClass->x`
  stood in the source shows in the address: `addiu v1,a1,%lo; lw N(v1)` against `addiu a1,a1,%lo; lw N(a1)` (ParticleSystemRenderGeneric).
- **A pointer set in front of a call** decides which address the loop optimiser hoists as `lui gX+OFFSET` (ShadowDoShadows). A copy of a node pointer keeps the register of an inline function's parameter alive over a call (XAIGetLookAhead_t_Pos).
- **A local that only holds a constant** can decide which values leave a loop first, and so exchange two saved registers (setImageTag). `i = 0;` at the top *and* in the `for` gives `move i,other_zero` (FeckLibInput).
- **A recorded local in another register** than yours is often assigned once more in code that is gone (ControlsDebugInfo), or holds the argument of an inline function: `tempval = x * x + z * z; dist = Math_Sqrt(tempval);` (WeaponLev_GunturretAim).
- **An expression in two calls** lands in one register with its own temporaries; a local for it takes others when it is set elsewhere too (GameRaceUpdate).
- **Stack slots** of a block's locals are free again at the end of the *enclosing* braces: `else { if (b) { sVec3 v; } }` frees v for later blocks, `} else if (b) { sVec3 v; }` doesn't. A frame that is 16 bytes too large or too small can
  be just that (ParticleSystemUpdateGeneric).

### Where functions stand

- Inline helpers of a library's `.c` file stand at the top of the file; `show.py` gives them low line numbers. With that alone six functions of the prototype matched untouched (Collision.c).
- An inline function must be defined in front of the function that inlines it: Mat33_Det stands in front of Mat33_CopyInverse.
- Where a call of an inline function stands, in front of or behind a calculation, can change the registers of the whole function: XDMAAddFlush took XRenderObject from 344 different instructions to 32.

### When only registers differ

- Move an initialisation from the declaration to where the value is first needed, even when it leaves no code: `damageDone = damage;` inside the `if` (DestructDamageReceive).
- Exchange operands, turn comparisons round, look for a local without a record, then for an assignment that is gone. The compiler's own dumps say which variable was served first: the priority is `floor(log2(uses)) * uses / length`. In two functions
  that showed which variable had one use too few.

## Optimised files, found in Music 3000

Ten files have `-O2`, dj_supermixer.c has `-O1`. The debug info lists most locals, but not one that was merged with another, that only holds a constant, or that comes from a division (`mflo`).

### -O2: values and registers

| code | source |
|---|---|
| a constant stays in a register for `mult`, `div` or `div.s` | a local with that value: `float nr_lines = 256.0f;`. `x / 256.0f` turns into a multiplication |
| `li v1,-1; slt t,v1,x; addiu y,x,15; movn y,x,t; sra 4` | plain `x / 16`, signed |
| `slt; movz` or `movn` | `a < b ? a : b`. `<=` and `>=` come from library.h's MIN and MAX |
| `move v1,T; movz v1,n` | `cond ? T : n`, with n read into a local before. Read in place it gives `movn` |
| `li a,1; slt c,i,n; movn a,zero,c` | `if (i >= n) { a = 1; } else { a = 0; }`. The other order, or `?:`, gives `slt; xori` |
| two of three locals change registers | the two may be initialised in a statement of their own: `maxr = maxi = 0.0f;` |
| the only difference is that two locals have each other's register | their scope: put one into the block where it is used (hum_spawn_finished), or the names are the wrong way round (findNote: the debug info gives the register) |
| `(y + r * t + 2) + t` in this order | `y + r * t + (t - 2) + 4`: write what the numbers mean (offset 4, height t - 2). Every form with a plain `+ 2 + t` failed |
| `a = 0.0f; b = 0.0f;` / `a = b = 0.0f;` | `sw zero` / `mtc1` |
| a chain of constants, or-ed in several steps | some came from locals: literals alone are folded into one |
| `lb` for a parameter on the stack that the debug info calls int | it is a `char` (NARROW in `tools/extract.py`) |
| `memcpy` that begins with `or; andi 7` and has two loops | a structure of more than 64 bytes. An assignment gives one loop |

### -O2: jumps and loops

| code | source |
|---|---|
| an early exit goes to the function's last `return`, and the variable is used once less than in your version | `break` in place of `return x`. `if (c != 0) { continue; } break;` and `if (c == 0) { break; }` differ in the jump |
| `return x; ... return y;` with the jump the other way round | `if (!(a < b)) { return y; } return x;`. For floats `a >= b` is another instruction |
| `slt; beqz; slt; xori` / two jumps to `li v0,1` | `return a && b;` / `if (a && b) { return 1; } return 0;` |
| the loop counts down | without calls in it the compiler turns `for (i = 0; i < n; i++)` round itself; with calls the source does it |
| a store never stands in the delay slot of the jump behind it, or a global is loaded twice without a store in between | the global is `volatile` |
| no tail call at the end / tail calls | `if (n <= 0) { return; }` at the top / `if (n > 0) { ... }` around everything |
| `*to++` in all arms, one `addiu` behind them | the same: the compiler joins them |
| `$v0` is free right behind a call | the function returns nothing |
| functions in another order | `inline` functions come out at the end of the file |
| 4 `nop` more before a jump back, in a loop that isn't short | the assembler, not the source (Load_Video_Library_Riff) |

### -O1

| code | source |
|---|---|
| `move v1,zero; sll v1,v1,2`; addresses worked out again in each block; lines in order | how to tell `-O1` |
| (x_offset + 75) worked out in front of the loop | `x + 75 + x_offset`; `(n - 2) + track` is `n + (track - 2)` |
| `li 2; slt; movz` / `slti; movn` | `x < 3 ? 1 : 2` / `x > 2 ? 2 : 1` |
| which of two loads leaves the loop first | the order of the operands: `info.y + xyz.y` |
| the shift stands in front of the multiplication | `(n - 1) << 1`. `* 2` lets it move |
| the compiler stops with "Internal compiler error in function const_hash" | a structure copied from a constant element of an initialised const table. The original had a local with initial values |

## Optimised files (-O2), from MTV Music Generator 2: render.c, rendfunc.c, file.c

There are no drafts and no recorded places of locals, but the debug info has the register of each local that has one.

| code | source |
|---|---|
| `sltiu` or `sltu` at the end of a loop over a table | the bound is unsigned: `i < sizeof(t) / sizeof(t[0])` |
| `(x + 4) + pos` against `x + (pos + 4)` | the grouping is kept: `(x + 4 + pos)` and `(x + pos + 4)` are different code |
| `c.lt.s` in a minimum or maximum | `a < b ? a : b`, `a > b ? a : b`; the MIN and MAX of library.h give `c.le.s` |
| `mov.s` in the slot of `bc1f`, one result | `if (r < 0.0f) { r = 0.0f; } return r;` |
| two loads of the result | `if (r < 0.0f) { return 0.0f; } return r;` |
| `slt; movz` or `movn` | `MIN(len, x)` of ints; `if (x == n) { w = ...; }` on a local |
| no `j` to the last function called, where another function has it | something stands behind the call, or the function begins with `if (!p) { return; }` |
| `lbu` from the caller's stack when the function starts | the parameter is `unsigned char`, though the debug info says `int` |
| `move` of the first register behind `sra; sll; subu` | `a / 2048` followed by `a % 2048` |
| the body of another function inside, and that function as well | it is `inline`, not `static` |
| a constant that isn't folded, `li v1,128; dsll v0,v1,8` | a variable; it leaves no record |
| two line numbers for one call | the last argument had a statement of its own: `frame = a - o * b; f(x, frame);` |
| an address that starts at `t + 16` and has a line of its own for its step | a second counter, `t[nr]` with `nr++` in the body |
| many lines between a `switch` and its first statement | each case has its own body; the compiler merged the equal ones |
| `mult a,s0,a` against `mult a,a,s0` | the order of the factors: `o * lag` against `lag * o` |
| `if` against `?:` for a limit | `if (x < a) { x = b; }` leaves constants alone that `x = x < a ? b : x` folds |
| `x + 16 > 640` in one branch and `x + 160 > 640` in the other | each branch has its own test; only the end is shared |
| `move s3,a2; move s5,s3` at the start | `local = param`: the compiler turns the two around, so s3 is the local and s5 the parameter |

The register of a recorded local says who is who: in render_save_to_mem the second loop counts in s3, and s3 is `offset`, not `i`.

## What the line and scope records give

- **A line per statement.** `.mdebug` has a `$LMn` symbol where each source line starts: its value is the address, its
  index field the line. All 1,897 functions have them. Several can sit at one address: the last is the statement there,
  the others left no code (a brace, a declaration, a statement without effect).
- **A condition has one line however long it is,** so a branch without a line of its own belongs to an expression: `&&`,
  `||`, `?:`.
- **The step of a `for` has the line of its head again.** That is how `for` and `while` are told apart.
- **`} else if (x) {`** is noted at the jump over it, not at the test.
- **Blocks.** N_LBRAC/N_RBRAC mark a nested block only when it has no variables of its own and something was declared in it
  all the same. A call without a prototype does that, because the implicit declaration belongs to the block; so does `extern`.
  The function's own block is marked when no variable is declared at its top. The game called game_SndPlaySystem,
  Magmtx_RotateY and others without a prototype. It matters for floats, which then travel as doubles in integer registers;
  see the table.
- **A nested block with variables isn't marked.** It leaves records without code instead: one for its first line, unless that
  declaration has a value, and one for its closing brace. Which variables are in it isn't recorded.
- **Code moved by the compiler.** Even at -O0 it merges a block into its only predecessor, so a loop's exit code sits at the
  exit test and a lone `return` at the end of the function. The line numbers put it back.
- `show.py NAME` prints lines and blocks now.

### Switches and copies

- The values of `switch` get their stack slots in the order in which the switches end. A slot out of order means that the nesting is
  wrong (render_raster: the switch ends before the code behind it, and each case ends in `continue`).
- `&a[i + n]` and `a + i + n` give different code: one load moves. Try both.
- A structure is copied with `ld/sd` only if its type is aligned to 8 or more, else with `ldl/ldr`.
- `(&p->color)->red` where `p->color.red` gives other code: a macro that takes the address (COLOR2INT, SET_VECTOR).
- An empty branch in a draft in front of an `else`, with a compare of doubles, is usually a plain `if`.
- **Swapped stack slots of two switches** mean that the switches stand one behind the other, not one in the other: the first one ends first and keeps the first slot (game_PlayBound).
- **`case N: break;`** can leave nothing but a wider range test, because the compiler merges it with its neighbours (GSND_PlayHolePre). The Japanese release still has the jumps,
  and its jump tables show such cases, too (GSND_JikkyoBound).

### Tables

- A table of a file that was declared as `name[]` has the record `ar1;0;-1` for its type, whatever its length. All 135 are written that way
  in src/. If ours then comes out too short (DECLARE), the original wrote the zeros at the end out: a closing 0, for example.
- `(&game->score)->point[0]`, as in ADVANTAGE_COURT(&game->score), and `game->score.point[0]` can be different code
  (game_SetServerAndReturner, game_PointProc).

### Local variables

- **`do { } while (0)` in a macro** leaves no code, but it keeps the compiler from moving the end of an outer loop in front of an inner loop's body
  (RwIm3DVertexSetRGBA in game_DrwSpecGround).
- When all loop variables rotate through several registers, and the debug info lists them before a local with a lower place on the stack, they
  were declared `register`. A `register` variable with a constant value leaves no debug record.
- **`register`.** When the debug info lists a local before others that have lower stack offsets, a whole group was declared
  `register`: k, s, scl, grav_k and bl_rs in BALL_MoveFast. Only one of them gets a register; the others go behind the ordinary locals.
- **`for (; x;)`** exists: the jump back has the line of the head, and there is nothing to step (ExAnimStop, RhSkinAnimStopAllAnims).
- **A draft's gotos** around a product may be `x * (c ? -1.0f : 1.0f) > 0.0f`: the compiler moves the product into both arms.
