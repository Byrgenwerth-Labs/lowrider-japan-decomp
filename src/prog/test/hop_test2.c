// hop_test2.c -- tests of the developers: two cars that hop, effects, a look at a stage

// The original's file had no prototype for at least one of these three; that it had none of them is a guess
#define UsbMouse_read SharedUsbMouse_read
#define UsbMouse_getParam SharedUsbMouse_getParam
#define UsbMouse_change_device SharedUsbMouse_change_device
#include "common.h"
#undef UsbMouse_read
#undef UsbMouse_getParam
#undef UsbMouse_change_device

static void bg_setup(void);

void (*viewer_jump[])() = { cmn_fadein_wait, hop_job, cmn_fadeout_wait };

/*
================
bg_setup

Sets the camera and the lights, loads the scene of the special tricks, and puts the two cars into their places
================
*/
static void bg_setup(void)
{
    cameraSetPos(&pDefaultGC->camera, 740.0f, -53.0f, 605.2f);
    pDefaultGC->camera.rot.x = -0.027489f;
    pDefaultGC->camera.rot.y = 0.96172f;
    pDefaultGC->camera.rot.z = -0.119671f;
    pDefaultGC->camera.rot.w = -0.243538f;
    pDefaultGC->camera.viewangle = 1.1f;
    pDefaultGC->camera.rot = qtNormalize(pDefaultGC->camera.rot);

    SetNLight(&pDefaultGC->light, 0, 0.3f, 0.5f, 0.5f);
    SetNLight(&pDefaultGC->light, 1, -0.3f, -0.3f, -0.5f);
    SetNLight(&pDefaultGC->light, 2, -5.0f, 0.3f, 0.9f);
    SetNLightCol(&pDefaultGC->light, 0, 0.55f, 0.55f, 0.55f);
    SetNLightCol(&pDefaultGC->light, 1, 0.3f, 0.3f, 0.3f);
    SetNLightCol(&pDefaultGC->light, 2, 0.2f, 0.2f, 0.2f);
    SetAmbient(&pDefaultGC->light, 0.01f, 0.01f, 0.01f, 1.0f);
    pDefaultGC->vu1_setting.specular_rate = 1.2f;

    pDefaultGC->light.ptPoint_light->fvCol[0] = 64.0f;
    pDefaultGC->light.ptPoint_light->fvCol[1] = 64.0f;
    pDefaultGC->light.ptPoint_light->fvCol[2] = 32.0f;

    SG_read_init(&tSG_Waza, kFN_BG_WAZA_P64, 35, kFN_BG_WAZA_BIN);
    SG_setDefaultLight(&tSG_BG);

    tSG_Car.obj->pos.x = 50.0f;
    tSG_Car.obj->pos.y = -250.0f;
    tSG_Car.obj->pos.z = -200.0f;
    tSG_Car2.obj->pos.x = -50.0f;
    tSG_Car2.obj->pos.y = -50.0f;
    tSG_Car2.obj->pos.z = 200.0f;
}

/*
================
hop_job

Runs while a test does: reads the mouse, and ends the test when L1, R1, L2, R2 and Select are pressed together
================
*/
void hop_job(void)
{
    UsbMouse_read();
    UsbMouse_getParam(0);
    if (UsbMouse_change_device()) {
        printf("mouse remove / connect \n");
    }

    if ((pad1 & (SCE_PADL1 | SCE_PADR1 | SCE_PADL2 | SCE_PADR2 | SCE_PADselect))
            == (SCE_PADL1 | SCE_PADR1 | SCE_PADL2 | SCE_PADR2 | SCE_PADselect)) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_MEMORYCARD_CHECK);
    }
}

/*
================
Hop_test2

A test with two cars that hop, one for each pad. Select stops them, and left and right change two textures of the first car.
================
*/
void Hop_test2(void)
{
    int mode = tOrder.main_mode;
    static float timer = 0.0f;

    SubModeWorkInit();
    sceGsSyncV(0);

    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    bg_setup();

    UsbMouse_init();

    imp_posture_init(&imp, &tSG_Car);
    imp_setPos(&imp, 250.0f, -100.0f, 100.0f);
    imp_posture_init(&imp2, &tSG_Car2);
    imp_setPos(&imp2, -250.0f, -100.0f, 100.0f);

    SG_setDefaultCamera(&tSG_BG);
    printf("hop test2\n");

    SG_calcPreset(&tSG_Car);
    SG_calcPreset(&tSG_Car2);
    SG_calcPreset(&tSG_BG);
    SG_calcPreset(&tSG_Parts);
    Framework_setup(&pDefaultGC->fw);

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);

        timer += PI / 240.0f;
        if (timer > PI * 2.0f) {
            timer -= PI * 2.0f;
        }
        pDefaultGC->light.ptPoint_light->fvPosition[0] = 340.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[2] = cosf(timer) * 700.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[1] = -50.0f;

        viewer_jump[tOrder.sub_mode]();

        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);

        if (trg1 & SCE_PADselect) {
            gPause ^= 1;
        }
        if (!gPause) {
            imp_posture_pad(&imp, 0);
            imp_posture(&imp, 0);
            imp_setDef(&imp);
            imp_posture_pad(&imp2, 1);
            imp_posture(&imp2, 1);
            imp_setDef(&imp2);
        }

        EfxStage_randamAnim(&tEfx, 1);
        SG_makeTexSortIdx(&tSG_BG);

        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 1);

        SG_drawShadow2BG(&tSG_Car, &tSG_BG, pDefaultGC, 0, 450.0f, 2000.0f);
        SG_drawShadow2BG(&tSG_Car2, &tSG_BG, pDefaultGC, 0, 450.0f, 1000.0f);
        Event();

        tSG_Car.obj[29].tex1_id = Pad_selLR(trg1, tSG_Car.obj[29].tex1_id, 0, 17);
        tSG_Car.obj[70].tex1_id = Pad_selLR(trg1, tSG_Car.obj[70].tex1_id, 0, 17);
        SG_makeTexSortIdx(&tSG_Car);

        GC_frameEnd(pDefaultGC);
    }

    printf("end hop_test2\n");

    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    printf("exit hop_test2 \n");
}

/*
================
effect_test

A test of the effects: cross starts sparks, cheers and rubbish that is thrown, circle flashes, booing and money. Square with left and right turns an
angle that nothing reads.
================
*/
void effect_test(void)
{
    LensFlare(0, 1);

    if (trg1 & SCE_PADRdown) {
        ReqSparkLauncher(tSG_Car.obj->pos.x, -250.0f, tSG_Car.obj->pos.z, pDefaultGC->fw.counter * 0.01f, pDefaultGC->fw.counter * 0.02f);
        ReqBooingLauncher(0);
        ReqGomiLauncher(0);
    }

    if (pad1 & SCE_PADRleft) {
        static float ppp = 1.0f;

        ppp = Pad_editRot(pad1, SCE_PADLright, SCE_PADLleft, ppp);
    }

    if (trg1 & SCE_PADRright) {
        ReqFlashLauncher(128, 6);
        ReqBooingLauncher(1);
        ReqMoney(0, 0, 50, 0);
        ReqMoney(0, 1, 50, 0);
    }
}

/*
================
stage_viewer

A test that shows a stage with two cars and smoke
================
*/
void stage_viewer(void)
{
    int mode = tOrder.main_mode;
    static float timer = 0.0f;

    SubModeWorkInit();
    sceGsSyncV(0);

    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    bg_setup();

    Framework_setup(&pDefaultGC->fw);
    Framework_setBGCOL(&pDefaultGC->fw, 10, 145, 20);

    PF_reset(&tDispInfo);
    EfxStage_create(&tEfx, &tSG_BG, &tSG_AA);
    Efx_Car_init(&tSG_Car, &tSG_Car2);
    ReqSmokeLauncher(128, 8);

    fbsave_init();
    fbsave_create(512, 224);
    SG_calcPreset(&tSG_Car);
    SG_calcPreset(&tSG_Car2);
    SG_calcPreset(&tSG_BG);

    printf("exec viwer\n");

    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        FP_frame_init();

        timer += PI / 240.0f;
        if (timer > PI * 2.0f) {
            timer -= PI * 2.0f;
        }
        pDefaultGC->light.ptPoint_light->fvPosition[0] = 340.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[2] = cosf(timer) * 700.0f;
        pDefaultGC->light.ptPoint_light->fvPosition[1] = -50.0f;

        viewer_jump[tOrder.sub_mode]();

        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 50000.0f);

        SG_draw(&tSG_BG, &pDefaultGC->view_clip, tConfig.DrawEventColi, 1);
        SG_draw(&tSG_Car, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);
        SG_draw(&tSG_Car2, &pDefaultGC->view_clip, tConfig.DrawEventColi, 0);

        Event();
        GC_frameEnd(pDefaultGC);
    }

    fbsave_destroy();
    SG_destroy(&tSG_Waza);

    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
}
