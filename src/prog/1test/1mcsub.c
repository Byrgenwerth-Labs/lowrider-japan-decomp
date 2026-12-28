// 1mcsub.c -- what the game keeps on the memory card: three files, and how the saved game in the last of them is laid out

#include "common.h"

#define SAVE_NAME "BISLPS-20245"                            // our name: the directory of the game, and the file with the saved game
#define OFFSET(MEMBER) ((int) &((StMcSystemData *) 0)->MEMBER)    // our name

static int CulculateCheckSum(void *Buff, int Size);
static int CulculateBlockDataCS(StMcBlockData *Buff);
static int CulculatePaintDataCS(StMcPaintData *Buff);
static int IsOkBlockData(StMcBlockData *Buff);
static int IsOkPaintData(StMcPaintData *Buff);
static void ResetMcardData(StMcSystemData *Data);
static void *GetIconsysDataAddress(int Type, void *Data);
static void *GetIconDataAddress(int Type, void *Data);
static void DestroyIconData(void);
static void *CreateSystemData(int Type, void *Data);
static void DestroySystemData(void);

// What the browser of the PlayStation 2 shows. The title is "LOW RIDER" in the wide letters of Shift-JIS
static sceMcIconSys ICON_SYS = {
    { 'P', 'S', '2', 'D' }, 0, 32, 0, 96,
    {
        { 128 },
        { 0, 128 },
        { 0, 0, 128 },
        { 128, 128, 128 }
    },
    {
        { 0.5f, 0.5f, 0.5f },
        { 0.0f, -0.4f, -0.1f },
        { -0.5f, -0.5f, 0.5f }
    },
    {
        { 0.48f, 0.48f, 0.03f },
        { 0.5f, 0.33f, 0.2f },
        { 0.14f, 0.14f, 0.38f }
    },
    { 0.5f, 0.5f, 0.5f }, "\202k\202n\202v\201@\202q\202h\202c\202d\202q", "lowrider.ico", "lowrider.ico",
    "lowrider.ico", { 0 }
};
static int create_icon;
static int McMessageNum;

/*
================
CulculateCheckSum

The sum of the bytes, with their signs
================
*/
static int CulculateCheckSum(void *Buff, int Size)
{
    int cs;
    int ii;

    for (ii = 0, cs = 0; ii < Size; ii++) {
        cs += ((char *) Buff)[ii];
    }

    return cs;
}

/*
================
CulculateBlockDataCS

The checksum of a saved game
================
*/
static int CulculateBlockDataCS(StMcBlockData *Buff)
{
    return CulculateCheckSum(&Buff->GAME, sizeof(Buff->GAME) + sizeof(Buff->FAN));
}

/*
================
CulculatePaintDataCS

The checksum of a saved picture
================
*/
static int CulculatePaintDataCS(StMcPaintData *Buff)
{
    return CulculateCheckSum(Buff->DATA, sizeof(Buff->DATA));
}

/*
================
IsOkBlockData

Is the checksum of a saved game right?
================
*/
static int IsOkBlockData(StMcBlockData *Buff)
{
    int cs = CulculateBlockDataCS(Buff);    // our name

    return cs == Buff->CheckCode ? -1 : 0;
}

/*
================
IsOkPaintData

Is the checksum of a saved picture right?
================
*/
static int IsOkPaintData(StMcPaintData *Buff)
{
    return CulculatePaintDataCS(Buff) == Buff->CheckCode ? -1 : 0;
}

/*
================
ResetMcardData

Empties the file: the four saved games and the picture count as unused
================
*/
static void ResetMcardData(StMcSystemData *Data)
{
    int ii;

    Data->HEADER.LastAccessBlock = 0;
    for (ii = 0; ii < 1; ii++) {
        Data->PAINT[ii].IsUse = 0;
        Data->PAINT[ii].CheckCode = CulculatePaintDataCS(&Data->PAINT[ii]);
    }
    for (ii = 0; ii < 4; ii++) {
        Data->BLOCK[ii].IsUse = 0;
        Data->BLOCK[ii].CheckCode = CulculateBlockDataCS(&Data->BLOCK[ii]);
    }
}

static void *IconData = NULL;

/*
================
OpenMcIconData

Loads the icon, unless it is there
================
*/
void OpenMcIconData(void)
{
    if (!IconData) {
        IconData = MallocStreamRead(snLR_ICO);
    }
}

/*
================
CloseMcIconData

Frees the icon
================
*/
void CloseMcIconData(void)
{
    if (IconData) {
        QfreeX(IconData);
        IconData = NULL;
    }
}

/*
================
GetIconsysDataAddress

What the file icon.sys has to hold
================
*/
static void *GetIconsysDataAddress(int Type, void *Data)
{
    return &ICON_SYS;
}

/*
================
GetIconDataAddress

What the file with the icon has to hold. If the icon has to be loaded for that, DestroyIconData() frees it.
================
*/
static void *GetIconDataAddress(int Type, void *Data)
{
    if (!IconData) {
        OpenMcIconData();
        create_icon = -1;
    }

    return IconData;
}

/*
================
DestroyIconData

Frees the icon if GetIconDataAddress() loaded it
================
*/
static void DestroyIconData(void)
{
    if (create_icon) {
        create_icon = 0;
        CloseMcIconData();
    }
}

static StMcSystemData *McardBuff = NULL;

/*
================
CreateSystemData

What the file with the saved games has to hold when it is new: nothing but Data, which is its part Type (none if that is negative)
================
*/
static void *CreateSystemData(int Type, void *Data)
{
    McardBuff = malloc(sizeof(StMcSystemData));
    ResetMcardData(McardBuff);
    if (Type >= 0) {
        int off = GetMcAccessOffset(Type);
        int size = GetMcAccessSize(Type);    // our name

        memcpy((char *) McardBuff + off, Data, size);
    }
    return McardBuff;
}

/*
================
DestroySystemData

Frees what CreateSystemData() made
================
*/
static void DestroySystemData(void)
{
    free(McardBuff);
    McardBuff = NULL;
}

static StMcACCESS AccessTable[] = {    // by the kind of access
    { SAVE_NAME, OFFSET(BLOCK[0]), sizeof(StMcBlockData) },
    { SAVE_NAME, OFFSET(BLOCK[1]), sizeof(StMcBlockData) },
    { SAVE_NAME, OFFSET(BLOCK[2]), sizeof(StMcBlockData) },
    { SAVE_NAME, OFFSET(BLOCK[3]), sizeof(StMcBlockData) },
    { SAVE_NAME, OFFSET(PAINT), sizeof(StMcPaintData) },
    { SAVE_NAME, OFFSET(HEADER), sizeof(StMcHeaderData) },
    { SAVE_NAME, OFFSET(BLOCK), sizeof(StMcBlockData[4]) },
    { SAVE_NAME, OFFSET(HEADER), sizeof(StMcHeaderData) + sizeof(StMcBlockData[4]) },
    { SAVE_NAME, OFFSET(HEADER), sizeof(StMcSystemData) }
};

static StMcFILE FileTable[] = {
    { "icon.sys", sizeof(sceMcIconSys), GetIconsysDataAddress, NULL },
    { "lowrider.ico", 45224, GetIconDataAddress, DestroyIconData },
    { SAVE_NAME, sizeof(StMcSystemData), CreateSystemData, DestroySystemData }
};
static StMcINFO MC_LOWRIDER = { SAVE_NAME, 347, 3, FileTable, AccessTable };

/*
================
CreateMcInfo

Tells the memory card system about the files of the game
================
*/
void CreateMcInfo(void)
{
    McSYS.INFO = &MC_LOWRIDER;
}

static char *MSG_TABLE[] = {
    "NUKISASHI SURUNA", "LOADING", "LOAD COMPLETE", "LOAD ERROR", "SAVING", "SAVE COMPLETE", "SAVE ERROR",
    "FORMAT?", "FORMATING", "FORMAT ERROR", "CREATE FILE?", "CREATE FILE", "CREATE FILE ERROR", "NOT EXIST MCARD",
    "NOT CHANGE MCARD", "NOT PS2 MCARD", "BROKEN FILE", "NOT FILE", "EMPTY", "SAVE WO TUDUKEMASUKA?",
    "LOAD WO TUDUKEMASUKA?", "SELECT FILE", "UWAGAKI SURU?", "CHECK SHITEIMASU", "LOAD SHIPPAI START SURU?",
    "CARD NASHI KONOMAMA START SURU?", "YOURYOU NASHI KONOMAMA START SURU?", "FILE NASHI FILE TUKURU?",
    "NOT EXIST PAINT DATA"
};

/*
================
SetMcMessageNumber

Chooses the message that GetMcMessage() gives, or none with a negative number
================
*/
void SetMcMessageNumber(int MessageNum)
{
    McMessageNum = MessageNum;
}

/*
================
GetMcMessageNumber

The number of the message
================
*/
int GetMcMessageNumber(void)
{
    return McMessageNum;
}

/*
================
GetMcMessage

The message, or an empty text. Nothing in the game calls it.
================
*/
char *GetMcMessage(void)
{
    static char NTXT[] = "";
    int nn = McMessageNum;
    char *txt = nn >= 0 ? MSG_TABLE[nn] : NTXT;

    return txt;
}

/*
================
IsMcDataChecksumOK

Are the checksums in the part Type of the saved games right? The header has none.
================
*/
int IsMcDataChecksumOK(int Type, void *Buff)
{
    switch (Type) {
    case ACCESS_BLOCK0:
    case ACCESS_BLOCK1:
    case ACCESS_BLOCK2:
    case ACCESS_BLOCK3:
        if (!IsOkBlockData(Buff)) {
            return 0;
        }
        return -1;

    case ACCESS_PAINT:
        if (!IsOkPaintData(Buff)) {
            return 0;
        }
        return -1;

    case ACCESS_ALL_BLOCK: {
        int ii;

        for (ii = 0; ii < 4; ii++) {
            if (!IsOkBlockData(&((StMcBlockData *) Buff)[ii])) {
                return 0;
            }
        }
        return -1;
    }

    case ACCESS_HEAD_ALL_BLOCK: {
        int ii;

        for (ii = 0; ii < 4; ii++) {
            if (!IsOkBlockData(&((StMcSystemData *) Buff)->BLOCK[ii])) {
                return 0;
            }
        }
        return -1;
    }

    case ACCESS_ALL: {
        int ii;

        for (ii = 0; ii < 4; ii++) {
            if (!IsOkBlockData(&((StMcSystemData *) Buff)->BLOCK[ii])) {
                return 0;
            }
        }
        if (!IsOkPaintData(&((StMcSystemData *) Buff)->PAINT[0])) {
            return 0;
        }
        break;
    }

    case ACCESS_HEAD:
        break;
    }

    return -1;
}

/*
================
McCopyBlockDataToGameData

Goes on with a saved game
================
*/
void McCopyBlockDataToGameData(StMcBlockData *BlockData)
{
    tTitleSaveGame = BlockData->GAME;
    CopyBufferToFanData(BlockData->FAN);
}

/*
================
McCopyGameDataToBlockData

Writes down the present game to be saved
================
*/
void McCopyGameDataToBlockData(StMcBlockData *BlockData)
{
    BlockData->IsUse = -1;
    BlockData->GAME = tTitleSaveGame;
    CopyFanDataToBuffer(BlockData->FAN);
    BlockData->CheckCode = CulculateBlockDataCS(BlockData);
}

/*
================
McCopyPaintDataToGamePaint

Takes the saved picture for the mural, if there is one
================
*/
void McCopyPaintDataToGamePaint(StMcPaintData *PaintData)
{
    if (PaintData->IsUse) {
        memcpy(&tTitleMuralPaint, PaintData->DATA, sizeof(PaintData->DATA));
    }
}

/*
================
McCopyGamePaintToPaintData

Writes down the picture of the mural to be saved
================
*/
void McCopyGamePaintToPaintData(StMcPaintData *PaintData)
{
    PaintData->IsUse = -1;
    memcpy(PaintData->DATA, &tTitleMuralPaint, sizeof(PaintData->DATA));
    PaintData->CheckCode = CulculatePaintDataCS(PaintData);
}

/*
================
McResetHeaderAllBlock

Marks all four saved games as unused
================
*/
void McResetHeaderAllBlock(StMcSystemData *Buff)
{
    int ii;
    StMcBlockData *block;    // our name

    Buff->HEADER.LastAccessBlock = 0;
    for (ii = 0; ii < 4; ii++) {
        block = &Buff->BLOCK[ii];
        block->IsUse = 0;
        block->CheckCode = CulculateBlockDataCS(block);
    }
}

/*
================
DispGameBlock

Draws the card of one of the four saved games, or an empty one if it is unused
================
*/
void DispGameBlock(StMcSystemData *Data, int Number)
{
    StMcBlockData *block = &Data->BLOCK[Number];    // our name

    if (block->IsUse) {
        StGameTitle_SaveGame *game = &block->GAME;

        McDisp_card(0, -80, Number, game->club_name, GetTotalFansOfAllArea(block->FAN), game->radical, game->money);
    } else {
        McDisp_card(0, -80, Number, NULL, 0, 0, 0);
    }
}

/*
================
McGetTotalUseKB

The room on the memory card that the game needs, in kilobytes
================
*/
int McGetTotalUseKB(void)
{
    int size = 347;    // our name

    return size;
}
