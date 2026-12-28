// 1string.c -- names of files: taking them apart into drive, directory, name and ending, and putting them together

#include "common.h"

/*
================
GetEndCharPointer

Returns the place of the 0 at the end of a text
================
*/
char *GetEndCharPointer(char *Token)
{
    while (1) {
        u_int cc;

        cc = *Token;
        if (cc == '\0') {
            return Token;
        }
        Token++;
    }
}

/*
================
strxcpy

Copies the text from Start up to End, and returns its end. Nothing in the game calls it.
================
*/
char *strxcpy(char *Out, char *Start, char *End)
{
    while (Start < End) {
        *Out = *Start++;
        Out++;
    }
    *Out = '\0';
    return Out;
}

/*
================
strxcat

Puts the text from Start up to End behind another one
================
*/
char *strxcat(char *Out, char *Start, char *End)
{
    char *tex;

    tex = GetEndCharPointer(Out);
    while (Start < End) {
        *tex = *Start;
        tex++;
        Start++;
    }
    *tex = '\0';
    return Out;
}

/*
================
ChangeSlash2Yen

Turns every / into a \, which is a yen sign in Japan
================
*/
void *ChangeSlash2Yen(char *Strings)
{
    char *text;
    char cc;

    text = Strings;
    while ((cc = *text) != '\0') {
        if (cc == '/') {
            *text = '\\';
        }
        text++;
    }
    return Strings;
}

/*
================
ChangeYen2Slash

Turns every \ into a /
================
*/
void *ChangeYen2Slash(char *Strings)
{
    char *text;
    char cc;

    text = Strings;
    while ((cc = *text) != '\0') {
        if (cc == '\\') {
            *text = '/';
        }
        text++;
    }
    return Strings;
}

/*
================
CheckPath

Returns which parts a file's name has: 0x8 a drive, 0x4 a directory, 0x2 a name, 0x1 an ending
================
*/
int CheckPath(char *Path)
{
    char *txt;
    int ss;

    ss = 0;
    txt = strrchr(Path, ':');
    if (txt) {
        ss = 0x8;
        Path = txt + 1;
    }
    if ((txt = strrchr(Path, '\\')) != NULL || (txt = strrchr(Path, '/')) != NULL) {
        ss |= 0x4;
        Path = txt + 1;
    }
    if (*Path != '\0' && *Path != '.') {
        ss |= 0x2;
    }
    txt = strrchr(Path, '.');
    if (txt) {
        ss |= 0x1;
    }
    return ss;
}

/*
================
DecodePath

Takes those parts out of a file's name that Switch asks for, see CheckPath()
================
*/
char *DecodePath(char *OutFnm, char *InpFnm, int Switch)
{
    char tmp[128];
    char *path;
    char *txt;

    path = strcpy(tmp, InpFnm);
    *OutFnm = '\0';
    txt = strrchr(path, ':');
    if (txt) {
        if (Switch & 0x8) {
            strxcat(OutFnm, path, txt + 1);
        }
        path = txt + 1;
    }
    if ((txt = strrchr(path, '\\')) != NULL || (txt = strrchr(path, '/')) != NULL) {
        if (Switch & 0x4) {
            strxcat(OutFnm, path, txt + 1);
        }
        path = txt + 1;
    }
    txt = strrchr(path, '.');
    if (txt) {
        if (Switch & 0x2) {
            strxcat(OutFnm, path, txt);
        }
        path = txt;
        if (Switch & 0x1) {
            strcat(OutFnm, path);
        }
    } else if (Switch & 0x2) {
        strcat(OutFnm, path);
    }
    return OutFnm;
}

/*
================
MixPath

Completes a file's name: every part that SouFnm doesn't have comes from BasFnm. Nothing in the game calls it.
================
*/
char *MixPath(char *OutFnm, char *SouFnm, char *BasFnm)
{
    int type;
    char tmp[128];
    char list[128];

    type = CheckPath(SouFnm);
    list[0] = '\0';
    if (type & (0x8 | 0x4)) {
        strcat(list, DecodePath(tmp, SouFnm, 0x8 | 0x4));
    } else {
        strcat(list, DecodePath(tmp, BasFnm, 0x8 | 0x4));
    }
    if (type & 0x2) {
        strcat(list, DecodePath(tmp, SouFnm, 0x2));
    } else {
        strcat(list, DecodePath(tmp, BasFnm, 0x2));
    }
    if (type & 0x1) {
        strcat(list, DecodePath(tmp, SouFnm, 0x1));
    } else {
        strcat(list, DecodePath(tmp, BasFnm, 0x1));
    }
    strcpy(OutFnm, list);
    return OutFnm;
}

/*
================
MakeFileName

Completes a file's name with the drive: the disc, or the developer's computer
================
*/
char *MakeFileName(char *Output, char *Input, int IsCDROM)
{
    char name[128];

    if (strchr(Input, ':')) {
        strcpy(name, Input);
    } else {
        name[0] = '\0';
        if (IsCDROM) {
            strcat(name, "cdrom0:/");
            strcat(name, Input);
            strcat(name, ";1");
            strupr(&name[7]);
            ChangeSlash2Yen(name);
        } else {
            strcat(name, "host:");
            if (!strstr(Input, "cdimage")) {
                strcat(name, "../cdimage/");
            }
            strcat(name, Input);
            strlwr(name);
            ChangeYen2Slash(name);
        }
    }
    strcpy(Output, name);
    return Output;
}
