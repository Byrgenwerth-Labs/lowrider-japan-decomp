// dataman.c -- loads the cars, the stage and its audience while another scene is on the screen

#include "common.h"
#include "baselib/sysv/sg.h"

static void loader_init(void);
static void loader_exit(void);
static void sg_create_ez(StSG *sg, void *bin, void *p64, int grp);
static void loader_job(void);

StLoadData tLoadData;
StNBReadIF read_if1;
StNBReadIF read_if2;
StSG tSG_Load;
StMKF *tMkf_Load;
static int loader_mode;

/*
================
LoadData_init

An order without any file
================
*/
void LoadData_init(StLoadData *pLoadData)
{
    memset(pLoadData, 0, sizeof(StLoadData));
    pLoadData->fid_stage = pLoadData->fid_visitor = pLoadData->fid_car1_bin =
            pLoadData->fid_car1_p64 = pLoadData->fid_car2_bin = pLoadData->fid_car2_p64 = -1;
}

/*
================
LoadData_blockReload

Builds the scenes of the cars, the stage and the audience once more from the files in the memory
================
*/
void LoadData_blockReload(StLoadData *pLoadData)
{
    LoadData_deleteAll(pLoadData);    // BUG: frees the files, too, and forgets where they were

    sg_create_ez(&tSG_Car, pLoadData->fsg[0].bin, pLoadData->fsg[0].p64, 21);
    sg_create_ez(&tSG_Car2, pLoadData->fsg[1].bin, pLoadData->fsg[1].p64, 22);
    sg_create_ez(&tSG_BG, pLoadData->fsg[2].bin, pLoadData->fsg[2].p64, 18);
    sg_create_ez(&tSG_AA, pLoadData->fsg[3].bin, pLoadData->fsg[3].p64, 32);

    SG_createShadowmap(&tSG_Car, 1);
    SG_createShadowmap(&tSG_Car2, 1);
}

/*
================
LoadData_deleteAll

Frees the cars, the stage and the audience, with their textures and files
================
*/
void LoadData_deleteAll(StLoadData *pLoadData)
{
    if (tSG_Car.flag & 0x2) {
        SG_destroy(&tSG_Car);
        Image_deleteGroup(21);
        Qfree(pLoadData->fsg[0].bin);
        Qfree(pLoadData->fsg[0].p64);
    }
    if (tSG_Car2.flag & 0x2) {
        SG_destroy(&tSG_Car2);
        Image_deleteGroup(22);
        Qfree(pLoadData->fsg[1].bin);
        Qfree(pLoadData->fsg[1].p64);
    }
    if (tSG_BG.flag & 0x2) {
        SG_destroy(&tSG_BG);
        Image_deleteGroup(18);
        Qfree(pLoadData->fsg[2].bin);
        Qfree(pLoadData->fsg[2].p64);
    }
    if (tSG_AA.flag & 0x2) {
        SG_destroy(&tSG_AA);
        Image_deleteGroup(32);
        Qfree(pLoadData->fsg[3].bin);
        Qfree(pLoadData->fsg[3].p64);
    }

    LoadData_init(pLoadData);
}

void (*asyncload_jump[])() = { cmn_fadein_wait, loader_job, cmn_fadeout_wait };

/*
================
loader_init

Starts to read the first two files, and loads the scene that is shown meanwhile
================
*/
static void loader_init(void)
{
    int bg;
    int ii;

    memset(&read_if1, 0, sizeof(StNBReadIF));
    memset(&read_if2, 0, sizeof(StNBReadIF));

    if (tLoadData.fid_car1_bin != -1) {
        ReqASyncRead(tLoadData.fid_car1_bin, NULL, &read_if1);
        ReqASyncRead(tLoadData.fid_car1_p64, NULL, &read_if2);
        loader_mode = 0;
    } else if (tLoadData.fid_car2_bin != -1) {
        ReqASyncRead(tLoadData.fid_car2_bin, NULL, &read_if1);
        ReqASyncRead(tLoadData.fid_car2_p64, NULL, &read_if2);
        loader_mode = 1;    // BUG: 1 starts to read the second car once more, 2 would wait for it
    } else {
        ReqASyncRead(tLoadData.fid_stage, NULL, &read_if1);
        ReqASyncRead(tLoadData.fid_stage + 1, NULL, &read_if2);
        loader_mode = 2;    // BUG: 2 waits for the second car, 4 would wait for the stage
    }

    bg = tLoadData.fid_sg_loading;
    SG_read_init(&tSG_Load, bg + 1, 64, bg);
    tMkf_Load = Qalloc(SG_getAnimNum(&tSG_Load) * sizeof(StMKF));
    for (ii = 0; ii < SG_getAnimNum(&tSG_Load); ii++) {
        MKF_init(&tMkf_Load[ii], SG_getAnimFile(&tSG_Load, ii));
    }

    SG_setDefaultCamera(&tSG_Load);
    SG_setDefaultLight(&tSG_Load);
}

/*
================
sg_create_ez

Builds a scene from its file bin and the textures of the file p64, which go into the image group grp
================
*/
static void sg_create_ez(StSG *sg, void *bin, void *p64, int grp)
{
    StPackFile pack;

    Pack_init(&pack);
    Pack_set(&pack, p64);
    Image_addPackData(&pack, grp, 0, 0);
    SG_init(sg, bin, grp);

    return;
}

/*
================
loader_job

Reads one pair of files after the other: the two cars, whose scenes are built at once, the stage, and the audience. Then it fades out. A job_mode of 4
means that a file is there.
================
*/
static void loader_job(void)
{
    switch (loader_mode) {
    case 0:
        if (read_if1.job_mode == 4 && read_if2.job_mode == 4) {
            tLoadData.fsg[0].bin = read_if1.read_buff;
            tLoadData.fsg[0].p64 = read_if2.read_buff;
            sg_create_ez(&tSG_Car, read_if1.read_buff, read_if2.read_buff, 21);
            tLoadData.fsg[0].flag = 0x20;
            loader_mode++;
        }
        break;
    case 1:
        ReqASyncRead(tLoadData.fid_car2_bin, NULL, &read_if1);
        ReqASyncRead(tLoadData.fid_car2_p64, NULL, &read_if2);
        loader_mode++;
        break;
    case 2:
        if (read_if1.job_mode == 4 && read_if2.job_mode == 4) {
            tLoadData.fsg[1].bin = read_if1.read_buff;
            tLoadData.fsg[1].p64 = read_if2.read_buff;
            sg_create_ez(&tSG_Car2, read_if1.read_buff, read_if2.read_buff, 22);
            tLoadData.fsg[1].flag = 0x20;
            loader_mode++;
        }
        break;
    case 3:
        ReqASyncRead(tLoadData.fid_stage, NULL, &read_if1);
        ReqASyncRead(tLoadData.fid_stage + 1, NULL, &read_if2);
        loader_mode++;
        break;
    case 4:
        if (read_if1.job_mode == 4 && read_if2.job_mode == 4) {
            tLoadData.fsg[2].bin = read_if1.read_buff;
            tLoadData.fsg[2].p64 = read_if2.read_buff;
            loader_mode++;
        }
        break;
    case 5:
        ReqASyncRead(tLoadData.fid_visitor, NULL, &read_if1);
        ReqASyncRead(tLoadData.fid_visitor + 1, NULL, &read_if2);
        loader_mode++;
        break;
    case 6:
        if (read_if1.job_mode == 4 && read_if2.job_mode == 4) {
            tLoadData.fsg[3].bin = read_if1.read_buff;
            tLoadData.fsg[3].p64 = read_if2.read_buff;
            loader_mode++;
        }
        break;
    case 7:
        cmn_fadeOut_submode(tOrder.sub_mode + 1, tLoadData.exit_mode);
        break;
    }
}

/*
================
loader_exit

Frees the scene that was shown meanwhile, and builds those of the cars, the stage and the audience
================
*/
static void loader_exit(void)
{
    int ii;

    for (ii = 0; ii < SG_getAnimNum(&tSG_Load); ii++) {
        MKF_destroy(&tMkf_Load[ii]);
    }
    Qfree(tMkf_Load);

    SG_destroy(&tSG_Load);
    Image_deleteGroup(64);
    sceGsSyncV(0);

    if (tSG_Car.flag & 0x2) {
        SG_destroy(&tSG_Car);
        Image_deleteGroup(21);
    }
    if (tSG_Car2.flag & 0x2) {
        SG_destroy(&tSG_Car2);
        Image_deleteGroup(22);
    }

    sg_create_ez(&tSG_Car, tLoadData.fsg[0].bin, tLoadData.fsg[0].p64, 21);
    sg_create_ez(&tSG_Car2, tLoadData.fsg[1].bin, tLoadData.fsg[1].p64, 22);
    sg_create_ez(&tSG_BG, tLoadData.fsg[2].bin, tLoadData.fsg[2].p64, 18);
    sg_create_ez(&tSG_AA, tLoadData.fsg[3].bin, tLoadData.fsg[3].p64, 32);

    SG_createShadowmap(&tSG_Car, 1);
    SG_createShadowmap(&tSG_Car2, 1);
}

/*
================
asyncload_disp

Draws the scene that is shown meanwhile, and the cars as soon as they are there
================
*/
void asyncload_disp(void)
{
    SG_draw(&tSG_Load, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    if (!(tSG_Car.flag & 0x2)) {
        return;
    }
    SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
    if (!(tSG_Car.flag & 0x2)) {    // BUG: tests tSG_Car instead of tSG_Car2
        return;
    }
    SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
}

/*
================
Md_ASyncLoad

The mode of the program that loads what tLoadData asks for. Its scenes are ready when it ends.
================
*/
void Md_ASyncLoad(void)
{
    int mode = tOrder.main_mode;

    Qmem_report();
    SubModeWorkInit();
    sceGsSyncV(0);

    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 0, 45, 0);
    loader_init();
    sceGsSyncV(0);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        asyncload_jump[tOrder.sub_mode]();
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);
        Event();
        asyncload_disp();
        FS_eventCall();
        GC_frameEnd(pDefaultGC);
    }

    Framework_exit(&pDefaultGC->fw);
    loader_exit();
    FB_destroy(&pDefaultGC->fb);
    Qmem_report();
}
