#!/bin/bash
# planted.sh -- plant mistakes in a copy of this project, and see whether tools/rules.c and tools/compare.py report them. Run it in WSL; tools/selftest.sh does.
#
# The examples of tools/tests/rules can't show everything: they are code of another game, which wasn't optimised. This is about assembly, the places of
# config/proposed.csv and config/accepted.csv, the macros and registers that only some functions may use, `volatile`, the order of the functions, addresses in two halves, texts and tables.
# Each case changes one thing in the copy, runs one tool, looks for one message, and puts everything back.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
EXE=$(sed -n 's/.*"exe": *"\([^"]*\)".*/\1/p' "$ROOT/config/game.json")
[ -f "$ROOT/orig/$EXE" ] || { echo "planted.sh: no $EXE in orig/"; exit 2; }
T=$(mktemp -d /tmp/gg-planted.XXXXXX) || exit 2
trap 'rm -rf "$T"' EXIT
mkdir -p "$T/orig" "$T/build/bin" "$T/kept" && cp -r "$ROOT/config" "$ROOT/include" "$ROOT/src" "$ROOT/tools" "$T/" && cp "$ROOT/orig/$EXE" "$T/orig/" &&
    { [ ! -d "$ROOT/build/obj" ] || cp -r "$ROOT/build/obj" "$T/build/"; } && make -s -j "${HH_JOBS:-2}" -C "$T/tools" 2>/dev/null || exit 2
cd "$T" || exit 2
EMPTY=baselib/sysv/gsad.c MENU=baselib/mdc/pack.c TEXT=baselib/deb/cons.c SHAKE=baselib/r1/gsmem.c DATA=prog/1test/1hydrau.c TABLE=baselib/const.c
ARMS=baselib/sysv/2_gamecamerasupport.c
PROPOSED=config/proposed.csv ACCEPTED=config/accepted.csv
bad=0 cases=0

# expect NAME PATTERN COMMAND...: the output of COMMAND must have a line that fits PATTERN, or with "none PATTERN" must not have one
expect() {
    local name=$1 want=$2 out no=; shift 2
    [ "$want" != "${want#none }" ] && no=1 && want=${want#none }
    out=$("$@" 2>&1); cases=$((cases + 1))
    if grep -q -- "$want" <<< "$out"; then found=1; else found=; fi
    if [ "$found" = "$no" ]; then
        bad=$((bad + 1)); echo "FAILED: $name: ${no:+not }wanted: $want"; grep '\[match\]\|CONSTANTS\|rror\|not in\|needs four' <<< "$out" | head -5 | cut -c1-250
    fi
}
# plant NAME FILE PERL PATTERN COMMAND...: change FILE with a perl expression first; it must change something
plant() {
    local name=$1 f=$2 change=$3; shift 3
    mkdir -p "kept/$(dirname "$f")"; cp "$f" "kept/$f"
    perl -0777 -i -pe "$change" "$f"
    if cmp -s "$f" "kept/$f"; then bad=$((bad + 1)); echo "FAILED: $name: nothing was planted in $f"; else expect "$name" "$@"; fi
    cp "kept/$f" "$f"
}
# upper ADDRESS VALUE: the upper half that the lui at ADDRESS of the original loads, or the number of an addiu
upper() {
    python3 - "orig/$EXE" "$1" "$2" <<'END'
import struct, sys
path, address, value = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
with open(path, "r+b") as f:
    d = f.read()
    table, n = struct.unpack_from("<I", d, 28)[0], struct.unpack_from("<H", d, 44)[0]
    for kind, offset, start, _p, size in (struct.unpack_from("<5I", d, table + 32 * i) for i in range(n)):
        if kind == 1 and start <= address < start + size:
            f.seek(address - start + offset)
            f.write(struct.pack("<H", value))
END
}
rules() { build/bin/rules "$@"; }
ASM='static inline void Invented(float *p)    \/\/ our name\n{\n    __asm__("lqc2 \$vf1, 0(%0)\\n sqc2 \$vf1, 0(%0)" : : "r"(p));\n}\n\n'
END='s/(void GsAD_open\(StGsAD \*pEnv, void \*buff\)\n\{\n.*?)(\n\}\n)/$1\n    '                                            # one more statement at the end of GsAD_open

expect "as it is" 'functions: 0 \[match\]' rules $EMPTY $MENU $TEXT $SHAKE $DATA

echo "assembly"
plant "an invented inline function of a .c file" src/$EMPTY "s/(?=\/\*\n=+\nGsAD_open\n)/$ASM/" 'Invented: R18 \[match\]' rules $EMPTY
plant "assembly that C could give" src/$EMPTY "$END"'__asm__("nop");$2/s' 'GsAD_open: R18 \[match\]' rules $EMPTY
plant "the same on the list of proposed places" src/$EMPTY "$END"'__asm__("nop");$2/s; system q(echo "GsAD_open,asm,,planted" >> config/proposed.csv)' "GsAD_open: R18 advisory.*waits for a decision" rules $EMPTY
sed -i '/planted$/d' $PROPOSED

echo "code that gives nothing"
plant "an unread local" src/$EMPTY 's/(void GsAD_open\(StGsAD \*pEnv, void \*buff\)\n\{\n)/$1    int other;\n\n    other = gsAlloc;    \/\/ unused\n/' 'GsAD_open: R17 \[match\] local other' rules $EMPTY
plant "an empty if" src/$EMPTY "$END"'if (gsAlloc) {\n    }$2/s' 'GsAD_open: R17 \[match\] empty if' rules $EMPTY
for list in $PROPOSED $ACCEPTED; do
    plant "code behind a return where nothing shows it ($list)" src/$EMPTY "$END"'return;    \/\/ the rest is never reached\n\n    gsAlloc = 0;$2/s; system q(echo "GsAD_open,return,,planted" >> '"$list)" 'GsAD_open: R17 \[match\]' rules $EMPTY
    sed -i '/planted$/d' $list
    plant "an entry that nothing needs ($list)" $list 's/\z/GsAD_open,unread,i,planted\n/' "GsAD_open: R17 \[match\] $list has" rules $EMPTY
    plant "an entry for a function that the game hasn't got ($list)" $list 's/\z/Invented,unread,i,planted\n/' 'needs four fields' rules $EMPTY
done
expect "an empty arm of a chain that is accepted" 'gcamsupportCameraMove: R17 advisory empty if: accepted in' rules $ARMS
expect "... and nothing else is wrong there" 'functions: 0 \[match\]' rules $ARMS
plant "... without its entry" $ACCEPTED 's/gcamsupportCameraMove,if,gCameraMode == CAMERATYPE_FIX,[^\n]*\n//' 'gcamsupportCameraMove: R17 \[match\] empty if' rules $ARMS
plant "... with its entry on the list of proposed places" $ACCEPTED 's/(gcamsupportCameraMove,if,gCameraMode == CAMERATYPE_FIX,)[^\n]*\n//; open(P, ">>config\/proposed.csv"); print P "$1planted\n"; close(P)' 'gcamsupportCameraMove: R17 \[match\] empty if' rules $ARMS
sed -i '/planted$/d' $PROPOSED
plant "... with an entry for another function" $ACCEPTED 's/gcamsupportCameraMove(,if,gCameraMode == CAMERATYPE_FIX,)/gcamsupportSetMode$1/' 'gcamsupportCameraMove: R17 \[match\] empty if' rules $ARMS
plant "... with an entry for another test" $ACCEPTED 's/(gcamsupportCameraMove,if,gCameraMode == )CAMERATYPE_FIX/$1CAMERATYPE_CRANE/' 'gcamsupportCameraMove: R17 \[match\] empty if' rules $ARMS
plant "... without its comment" src/$ARMS 's/(CAMERATYPE_FIX\) \{\n) *\/\/ nothing under[^\n]*\n/$1/' 'gcamsupportCameraMove: R17 \[match\] empty if: config.accepted.csv has it, but the braces need' rules $ARMS
plant "... an accepted one that gives no code" src/$EMPTY "$END"'if (0) {\n        \/\/ nothing under this test in the release\n    } else if (0) {\n        gsAlloc = 0;\n    }$2/s; system q(echo "GsAD_open,if,0,planted" >> config/accepted.csv)' 'GsAD_open: R17 \[match\] empty if: config/accepted.csv has it, but the instructions are the same' rules $EMPTY
sed -i '/planted$/d' $ACCEPTED
plant "an empty macro that isn't on a list" src/$EMPTY 's/(#include "common\.h"\n)/$1#define NOTHING() while (0) { }\n/; '"$END"'NOTHING();$2/s' 'GsAD_open: R17 \[match\] a macro that gives an empty ' rules $EMPTY
plant "a volatile local" src/$MENU 's/(    int align_mask;\n)(    int tmp)/$1    volatile int j;    \/\/ volatile: planted\n$2/' 'Pack_read: R17 \[match\] volatile local' rules $MENU

echo "registers, macros and volatile"
plant "a register in a function that isn't on the list" src/$EMPTY "$END"'*D4_QWC = 0;$2/s' 'GsAD_open: R17 \[match\] D4_QWC: only the functions' rules $EMPTY
plant "... and in one that is on it" src/$EMPTY "$END"'*D4_QWC = 0;$2/s; system q(echo "GsAD_open,uses,D4_QWC,planted" >> config/accepted.csv)' 'none R17 \[match\]' rules $EMPTY
sed -i '/planted$/d' $ACCEPTED
plant "sync.l in such a function" src/$EMPTY "$END"'SYNC();$2/s' 'GsAD_open: R17 \[match\] SYNC: only the functions' rules $EMPTY
plant "... which is assembly without an entry, too" src/$EMPTY "$END"'SYNC();$2/s' 'GsAD_open: R18 \[match\]' rules $EMPTY
plant "a register by its address" src/$EMPTY "$END"'*(volatile u32 *) 0x1000A000 = 0;$2/s' 'GsAD_open: R17 \[match\] volatile' rules $EMPTY
plant "a macro of the file's own around a register" src/$EMPTY 's/(#include "common\.h"\n)/$1#define KICK() (*D4_QWC = 0)\n/' 'R17 \[match\] D4_QWC outside a function' rules $EMPTY
plant "a volatile variable with a note that isn't on the list" src/$SHAKE 's/static int alloc_total;/static volatile int alloc_total;    \/\/ volatile: planted/' 'R17 \[match\] volatile alloc_total: config' rules $SHAKE
plant "an entry whose name its function doesn't use" $ACCEPTED 's/\z/GsAD_open,uses,D4_QWC,planted\n/' "GsAD_open: R17 \[match\] $ACCEPTED has D4_QWC" rules $EMPTY
plant "an entry that names the file, too" $ACCEPTED 's/\z/baselib\/sysv\/gsad.c:GsAD_open,unread,i,planted\n/' "GsAD_open: R17 \[match\] $ACCEPTED has" rules $EMPTY
plant "... and the wrong one" $ACCEPTED 's/\z/baselib\/mdc\/pack.c:GsAD_open,unread,i,planted\n/' 'needs four fields' rules $EMPTY

echo "declarations"
plant "an extern of a variable that globals.h has" src/$EMPTY 's/(#include "common\.h"\n)/$1\nextern int gPause;\n/' 'R2 \[match\] extern of gPause' rules $EMPTY
plant "... and with an entry for one of the file's functions" src/$EMPTY 's/(#include "common\.h"\n)/$1\nextern int gPause;\n/; system q(echo "GsAD_open,extern,gPause,planted" >> config/accepted.csv)' 'none R2 \[match\]' rules $EMPTY
sed -i '/planted$/d' $ACCEPTED

echo "order, addresses, texts and tables"
plant "two functions in the wrong order" src/$EMPTY 's/(\/\*\n=+\nGsAD_open\n.*?\n\}\n)\n(\/\*\n=+\nGsAD_close\n.*?\n\}\n)/$2\n$1/s' 'GsAD_open: R15 .*stands after GsAD_close' rules $EMPTY
plant "a table in another place" src/$DATA 's/(StHYDPAR HYD_7inc_normal [^\n]*\n)(.*)\z/$2$1/s' 'ORDER .*HYD_7inc_normal' build/bin/match $DATA
for tool in "python3 tools/compare.py" "build/bin/match Monitor_CurrentCourseName"; do
    expect "an address in two halves: $tool" 'MATCH .*Monitor_CurrentCourseName$' $tool
    upper 25723C 5F
    expect "the upper half of another address: $tool" 'DIFFERS.*Monitor_CurrentCourseName ' $tool
    upper 25723C 5E
done
expect "put back" 'none DIFFERS' python3 tools/compare.py
for tool in "python3 tools/compare.py" "build/bin/match $TEXT"; do
    plant "a letter of a variable's text: $tool" src/$TEXT 's/MWZmwz/MWXmwz/' '\(DECLARE\|VALUE\|CONSTANTS\|DIFFERS\).*' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $DATA"; do
    plant "a number in a table: $tool" src/$DATA 's/477\.0f, 175\.0f, 55\.0f/477.0f, 175.0f, 56.0f/' '\(DECLARE\|VALUE\|DIFFERS\).*HYD_8inc_normal' $tool
    plant "a float in a table: $tool" src/$DATA 's/0\.254f/0.2541f/' '\(DECLARE\|VALUE\|DIFFERS\).*HYD_10inc_hispeed' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $TABLE"; do
    plant "a table that is one entry too long: $tool" src/$TABLE 's/fvHalf\[4\] = \{ /fvHalf[5] = { 0.5f, /' '\(DECLARE\|VALUE\|DIFFERS\).*fvHalf' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $SHAKE"; do
    plant "a number in the code: $tool" src/$SHAKE 's/GsMem_getUse\(\) \* 256/GsMem_getUse() * 128/' 'DIFFERS.*GsMem_getRest ' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $EMPTY"; do
    plant "a variable of the same type: $tool" src/$EMPTY 's/gsAlloc\+\+;\n        Qfree/gPause++;\n        Qfree/' 'DIFFERS.*GsAD_destroy ' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $EMPTY"; do
    plant "a variable with another value: $tool" src/$EMPTY 's/gsAlloc = 0;\n\n/gsAlloc = 1;\n\n/' '\(VALUE\|DECLARE\).*gsAlloc' $tool
done
INNER=prog/1test/1carbody.c      # tbl stands in a loop's block, which the debug info left out: config/statics.csv
plant "a wrong value in a table inside of a loop" src/$INNER 's/tbl\[\] = \{ 0, 1, 3/tbl[] = { 0, 1, 2/' 'DIFFERS\|VALUE' build/bin/match $INNER
plant "... and in compare.py" src/$INNER 's/tbl\[\] = \{ 0, 1, 3/tbl[] = { 0, 1, 2/' 'DIFFERS.*SquarePosition2AverageNormal' python3 tools/compare.py
PIECE=src/prog/1test/1sndnum.inc  # C that another .c file includes: the rules read it as they read a header
plant "assembly in an included piece of C" $PIECE 's/(?=printf\("Auto Stream)/__asm__("nop");\n    /' 'PlayGameStreamAuto: R18 \[match\]' rules prog/1test/1sndsub.c
plant "a variable without its value, which only match reports" src/$EMPTY 's/gsAlloc = 0;\n\n/gsAlloc;\n\n/' '\(VALUE\|DECLARE\).*gsAlloc' build/bin/match $EMPTY
plant "a variable that is missing, which only compare.py reports" src/$DATA 's/\nStHYDPAR HYD_12inc_hispeed[^\n]*//' 'HYD_12inc_hispeed' python3 tools/compare.py
echo "$cases planted cases, $bad not as expected"
[ $bad = 0 ]
