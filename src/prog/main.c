// main.c -- the start of the program: the hardware, the library, what is always in the memory, and the loop that calls the functions of the modes

#include "common.h"

StGC defaultGC;
char cKanji[104900];

/*
================
deb_Reset

Empty. Nothing in the game calls it.
================
*/
void deb_Reset(void)
{
}

/*
================
EE_Reset

Resets the vector units, the DMA controller and the graphics synthesizer
================
*/
void EE_Reset(void)
{
    sceVpu0Reset();
    sceGsResetPath();
    sceDmaReset(1);
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
}

// the function of each mode, in the order of ENUM_SCENE_TBL (kMD_MEMORYCARD_CHECK ...)
void (*SceneJumpTable[])() = {
    AutoLoadMode, maker_logo_mode, opening_mode, demo_mode, title_mode, menuSel_mode, Md_option_menu, GameLoadMode,
    golden_carSel_mode, nameEntry_mode, home_mode, GameSaveMode, tuneShop_mode, paintTool_mode, areaMap_mode,
    StreetMode, HopGameCtrl, Dance_GameMode, Dance_GameMode, Md_gd_result, bodyShow_mode, MD_goldenEnding,
    Md_arcade_menu, arcade_carSel_mode, HopGameCtrl, Dance_GameMode, Dance_GameMode, Dance_GameMode,
    arcadeResult_mode, MD_arcadeEnding, debsel_mode4, HopGameCtrl, Dance_GameMode, stage_viewer, StreetMode,
    Dance_GameCheckMode, Loading_data_mode, Md_shoplist, PaintSaveMode, PaintLoadMode, NULL
};

static short iop_file[] = {
    kFN_IOP_SIO2MAN_IRX, kFN_IOP_MCMAN_IRX, kFN_IOP_MCSERV_IRX, kFN_IOP_PADMAN_IRX, kFN_IOP_LIBSD_IRX, kFN_IOP_SDRDRV_IRX, kFN_IOP_MODMIDI_IRX,
    kFN_IOP_MODHSYN_IRX, kFN_IOP_SNDDRV_IRX, kFN_IOP_USBD_IRX, kFN_IOP_USBMOUSE_IRX
};
char SsArg[] = { "maxtrack=16\0maxentry=8" };
char SsArg4[] = { "maxtrack=16\0maxentry=8" };
char SsArg2[] = { "maxtrack=16\0maxentry=8" };

/*
================
read_iop_modules

Loads the programs for the I/O processor: pads, memory cards, sound, mice
================
*/
void read_iop_modules(void)
{
    int ii;

    for (ii = 0; ii < sizeof(iop_file) / sizeof(iop_file[0]); ii++) {
        sceSifLoadModule(FS_sysname(FS_id2name(iop_file[ii]), gFsDefaultMedia), 0, NULL);
    }
    sceSifInitRpc(0);
}

/*
================
boot_job

Starts the I/O processor again with the system from the disc, and the disc drive
================
*/
void boot_job(void)
{
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceCdInit(SCECdINIT);
    sceCdMmode(SCECdCD);
    while (!sceSifRebootIop("cdrom0:\\IOPRP243.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceFsReset();
    sceCdInit(SCECdINIT);
    sceCdMmode(SCECdCD);
}

/*
================
main

Sets everything up, and then calls the function of the present mode for ever. Each of them returns when tOrder.main_mode has changed.
================
*/
int main(int argc, char **argv)
{
    gARGV = argv;
    gARGC = argc;
    EE_Reset();
    boot_job();
    Global_init();
    LoadData_init(&tLoadData);
    FS_init(szFileName, kFILE_NUM);
    FS_setDefaultMedia(FS_CDVD);
    read_iop_modules();
    sceUsbMouseInit();
    DMA_init();
    Dma_InterruptOpen();
    Pad_systemInit();
    Pad_useAnalogAuto(1);
    Pad_useVibe(1);
    Pad_usePress(0);
    Pad_useMultiTap(0);
    Mem_init(0x780000, 0x1FF0000, 0x80000, 0x14000, 0x5F00, 0x8000, 0x17FC200, 0x40000);
    OpenStreamFileSystem();
    OpenMemoryCardSystem();
    OpenSndSystem();
    GsMem_initAlloc(0, 0x3CE0);
    Image_init(200);
    GC_init(&defaultGC, 500);
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    pDefaultGC->fw.counter_e = 0;
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    GC_setDefaultGC(&defaultGC);
    cameraSetAngleZXY(&pDefaultGC->camera, 0.0f, 0.0f, 0.0f);
    cameraSetPos(&pDefaultGC->camera, 0.0f, 0.0f, -120.0f);
    pDefaultGC->camera.viewangle = 1.0f;
    Sprite_sys_init(64, 32, 2);
    Vif1_init(2048, 0);
    Fade_systemInit();

    FS_fileLoad(kFN_PS_KANJI_BIN, cKanji, 0, 0, gFsDefaultMedia);
    Kanji_init();
    Kanji_addFont(cKanji, 16, 16, 512, 128);
    Kanji_selFont(0);
    LightSetting_setup();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    Image_addPackedMPic(kFN_MPIC_SYS_P64, 128, 0, 0);
    Fix_init();
    Fix_addFont(128, 2, 8, 8);
    Fix_addFont(128, 0, 12, 12);
    Fix_addFont(128, 1, 16, 16);
    Fix_addFont(128, 5, 32, 32);
    Fix_selFont(128, 0);
    Fix_initSystemFont(128, 2, 0, 1);
    Fix_setZ(5);
    Cons_init();
    SG_read_init(&tSG_SidePnt, kFN_CAR_SIDEPNT_P64, 37, kFN_CAR_SIDEPNT_BIN);
    SG_read_init(&tSG_Mural, kFN_CAR_MURAL_P64, 33, kFN_CAR_MURAL_BIN);
    FB_destroy(&pDefaultGC->fb);
    Deb_setDisp(0);
    Framework_debmenu(0);
    GameTitle_init();
    TableInterface_DataReset();
    myMural_init(&tMuralITrans);
    randam_reset();
    Pad_portOpenAll();
    Framework_fbsave(0);
    SetMainMode(kMD_MEMORYCARD_CHECK);
    sceGsSyncV(0);

    while (1) {
        (*SceneJumpTable[tOrder.main_mode])();
    }
}
