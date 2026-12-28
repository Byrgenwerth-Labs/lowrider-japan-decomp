// 4file.c -- which mode comes after the screens of the memory card. They ask for it when they are done, tTitleSaveGame.game_after_return.

#include "common.h"

static int godlenSaveEndReturn;

/*
================
setGoldenSaveEndToReturn

Says which mode, kMD_..., comes after the next saving of the game. Who goes over to kMD_FILESAVE calls it first.
================
*/
void setGoldenSaveEndToReturn(int jmp_id)
{
    godlenSaveEndReturn = jmp_id;
}

/*
================
setFileSaveEndToReturn

After saving a game: the mode that setGoldenSaveEndToReturn() was given. `flag` isn't used
================
*/
void setFileSaveEndToReturn(int flag)
{
    tTitleSaveGame.game_after_return = godlenSaveEndReturn;
}

/*
================
setFileLoadEndToReturn

After loading a game: home when a game was loaded, `flag` is 1 then, or back to the menu
================
*/
void setFileLoadEndToReturn(int flag)
{
    if (flag == 1) {
        tTitleSaveGame.game_after_return = kMD_HOME;
        tTitleSaveGame.continu = 1;
    } else {
        tTitleSaveGame.game_after_return = kMD_MENUSEL;
    }
}

/*
================
setAutoLoadEndToReturn

After the start of the program: the maker's logo. `flag` is 1 when a game was loaded
================
*/
void setAutoLoadEndToReturn(int flag)
{
    if (flag == 1) {
        tTitleSaveGame.continu = 1;
    }
    tTitleSaveGame.game_after_return = kMD_MAKER_LOGO;
}

/*
================
setPaintSaveEndToReturn

After saving a mural: back to painting
================
*/
void setPaintSaveEndToReturn(void)
{
    tTitleSaveGame.game_after_return = kMD_PAITNTOOL;
}

/*
================
setPaintLoadEndToReturn

After loading a mural: back to painting
================
*/
void setPaintLoadEndToReturn(void)
{
    tTitleSaveGame.game_after_return = kMD_PAITNTOOL;
}
