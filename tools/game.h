// game.h -- what is particular to this game, for the C tools. tools/stabs.py has the same for the Python scripts: change both.
// Its name and its executable stand in config/game.json.

#ifndef HH_GAME_H
#define HH_GAME_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define GAME_OLDER "the older build"    // what the comments at the places of config/older-tests.csv would call it. There is none so far

// The number of $f0 in the debug records: a float that lives in $f20 is recorded in 58
#define GAME_FIRST_FLOAT 32

// The encoding of the game's texts, as iconv calls it. src/ is UTF-8; config/toolchain.json ("encoding") has Python's name for the same
#define GAME_ENCODING "EUC-JP"

// The bytes of the character at s
static __attribute__((unused)) int game_character(const unsigned char *s)
{
    return s[0] == 0x8F && s[1] >= 0xA1 && s[2] >= 0xA1 ? 3 : ((s[0] >= 0xA1 && s[0] <= 0xFE) || s[0] == 0x8E) && s[1] >= 0xA1 && s[1] <= 0xFE ? 2 : 1;
}

// The function behind the game's assert macro. It has none
#define GAME_ASSERT ""

// Was the game compiled with optimisation? What `draft` concludes from the order of unoptimised instructions doesn't hold then
#define GAME_OPTIMISED 1

// The alignment of a type that has one of its own, or 0. No record says so: tools/extract.py (ALIGNED) has the evidence.
static __attribute__((unused)) int game_alignment(const char *type)
{
    static const char *const vector[] = {"sceVu0FVECTOR", "sceVu0FMATRIX", "StVector4", "StQuat", "StMatrix", "StFaceParam", "StGameTitle_SaveGame"};
    for (size_t i = 0; i < sizeof vector / sizeof *vector; i++) {
        if (!strcmp(type, vector[i])) {
            return 16;
        }
    }
    return 0;
}

// The header that a file includes in place of common.h because of a type in its debug info, or NULL
static __attribute__((unused)) const char *game_header(const char *file, const char *type)
{
    (void) file;
    (void) type;
    return NULL;
}

// A variable that one file defines as raw memory and others use as a structure: the type those others give it, or NULL
static __attribute__((unused)) const char *game_view(const char *file, const char *variable)
{
    (void) file;
    (void) variable;
    return NULL;
}

// The type that a `void *` of the game points to in this file, or NULL
static __attribute__((unused)) const char *game_pointee(const char *file, const char *expression)
{
    (void) file;
    (void) expression;
    return NULL;
}

// Expressions for which include/library.h has a macro of ours: {what a draft would say, the macro}, the longest first
static __attribute__((unused)) const char *const game_phrase[][2] = {
    {NULL, NULL}
};

// Where a source file of the debug records stands under src/, or NULL when it isn't part of this project. The game was compiled in two folders on two disks: its own code
// in .../cpp/prog/ (prog/ here), the library that belongs to it in .../lr/base/ (baselib/ here, because the game includes its headers as ../baselib/).
// The last one is what tools/cc.sh writes into our own objects.
//
// Not part of it: Sony's libraries, newlib and the compiler's own, which have other folders (NOTES.md).
static __attribute__((unused)) const char *const game_roots[][2] = {
    {"/cpp/prog/", "prog/"}, {"/cpp/baselib/", "baselib/"}, {"/lr/base/", "baselib/"}, {"/lowrider/", ""}
};

static __attribute__((unused)) int game_kind(const char *file)            // is it a source file or a header, by its name?
{
    const char *dot = strrchr(file, '.');
    return dot && (!strcmp(dot, ".c") || !strcmp(dot, ".h") || !strcmp(dot, ".inc"));
}

static __attribute__((unused)) const char *game_source(const char *folder, const char *src)
{
    char *p = malloc(strlen(folder) + strlen(src) + 2), *part[64], *out;
    int n = 0;
    if (!p || !game_kind(src)) {
        free(p);
        return NULL;
    }
    sprintf(p, "%s%s", src[0] == '/' ? "" : folder, src);
    out = calloc(strlen(p) + 16, 1);
    for (char *q = strtok(p, "/"); q && n < 64; q = strtok(NULL, "/")) {
        if (!strcmp(q, "..") && n) {
            n--;
        } else if (strcmp(q, ".")) {
            part[n++] = q;
        }
    }
    for (int i = 0; out && i < n; i++) {
        strcat(strcat(out, "/"), part[i]);
    }
    for (size_t i = 0; out && i < sizeof game_roots / sizeof *game_roots; i++) {
        const char *at = strstr(out, game_roots[i][0]);
        if (at) {
            char *own = calloc(strlen(out) + 16, 1);
            if (own) {
                strcat(strcpy(own, game_roots[i][1]), at + strlen(game_roots[i][0]));
            }
            // the only .c file that another one includes: every .c file of src/ is compiled by itself, so here it has another ending
            return own && !strcmp(own, "prog/menu/cursor.c") ? "prog/menu/cursor.inc" : own;
        }
    }
    return NULL;
}

// The same, but a file that isn't part of the project keeps the name it has in the records
static __attribute__((unused)) const char *file_name(const char *folder, const char *src)
{
    const char *own = game_source(folder, src);
    return own ? own : src;
}

#endif
