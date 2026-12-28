// gc.c -- the graphics context: the screen, the lights, the camera and the frame of a picture

#include "common.h"

StGC *pDefaultGC;

/*
================
GC_init

Fills a context: 640 by 224 pixels, three parallel lights, two point lights, and makes it the default. alpha_sort_max isn't used: 500 transparent
objects can be sorted.
================
*/
void GC_init(StGC *gc, int alpha_sort_max)
{
    pDefaultGC = gc;
    Screen_init(&gc->screen, 640, 224);

    LightSetting_create(&gc->light, 2);
    SetNLight(&gc->light, 0, 0.7f, 0.0f, -0.5f);
    SetNLight(&gc->light, 1, 0.0f, 0.0f, 0.0f);
    SetNLight(&gc->light, 2, -0.7f, 0.4f, 0.4f);
    SetNLightCol(&gc->light, 0, 1.2f, 0.35f, 0.0f);
    SetNLightCol(&gc->light, 1, 0.7f, 0.7f, 0.7f);
    SetNLightCol(&gc->light, 2, 0.8f, 0.8f, 0.8f);
    SetAmbient(&gc->light, 0.5f, 0.5f, 0.5f, 1.0f);
    SetPLightPos(&gc->light, 0, -9562.0f, -220.0f, -4192.0f);
    SetPLightPos(&gc->light, 1, 1000.0f, -500.0f, 1000.0f);
    SetPLightCol(&gc->light, 0, 2.0f, 0.0f, 0.0f);
    SetPLightCol(&gc->light, 1, 0.0f, 2.0f, 0.0f);

    gc->vu1_setting.prim_set = 0;
    gc->vu1_setting.prim_mask = 0x7F8;
    gc->vu1_setting.func_id = 7;
    gc->vu1_setting.specular_rate = 1.2f;
    memset(&gc->camera.rot, 0, sizeof(gc->camera.rot));
    gc->camera.rot.w = 1.0f;
    AlphaObj_init(&gc->AlphaSort);
    AlphaObj_create(&gc->AlphaSort, 500);
}

/*
================
GC_destroy

Frees what GC_init() allocated
================
*/
void GC_destroy(StGC *gc)
{
    LightSetting_destroy(&gc->light);
    AlphaObj_destroy(&gc->AlphaSort);
}

/*
================
GC_makeMatrix

Works out the matrices of the camera and hands them, the lights and the fog to vector unit 1. For each picture, before anything is drawn.
================
*/
void GC_makeMatrix(StGC *gc)
{
    StVector4 v;

    cameraMakeMatrix(&gc->camera, (StMatrix *) gc->screen.fm_view_screen, &gc->screen.fm_projection, gc->screen.fv_viewport,
            (StMatrix *) gc->screen.fm_camera2);
    Vif1_setDefScreen(gc->screen.fm_view_screen);
    Vif1_setDefProjection(&gc->screen.fm_projection);
    Vif1_setDefViewportv(gc->screen.fv_viewport);
    Vif1_setDefCamera(gc->screen.fm_camera2);
    Vif1_setDefClip(gc->screen.clipZ_near, gc->screen.back_clip_val);
    Vif1_setDefNLight((StNormalLight *) gc->light.fvAmbient, &gc->vu1_setting);
    Vif1_setDefPLight(0, &gc->light.ptPoint_light[0]);
    Vif1_setDefPLight(1, &gc->light.ptPoint_light[1]);
    Vif1_setDefScale(fvOne);
    Vif1_setDefFunction(gc->vu1_setting.func_id, gc->vu1_setting.prim_mask, gc->vu1_setting.prim_set);
    sceVu0MulMatrix(gc->screen.fm_cameraview, gc->screen.fm_view_screen, gc->screen.fm_camera2);
    vuFogpara(&v, 0.0f, 255.0f, 2000.0f, gc->screen.clipZ_far);
    Vif1_setDefFog(&v);

    return;
}

/*
================
GC_frameStart

Begins a picture
================
*/
void GC_frameStart(StGC *gc)
{
    Framework_frameStart(&gc->fw);
    AlphaObj_loopinit(&gc->AlphaSort);
}

/*
================
GC_frameEnd

Ends a picture: sorts the transparent objects into it and sends it off
================
*/
void GC_frameEnd(StGC *gc)
{
    AlphaObj_sortdisplay(&gc->AlphaSort, &gc->camera);
    Framework_frameEntryJob(&gc->fw);
    Framework_frameSwap(&gc->fw);
}

/*
================
GC_setDefaultGC

Makes gc the context that the library uses
================
*/
void GC_setDefaultGC(StGC *gc)
{
    pDefaultGC = gc;
}

/*
================
GC_getDefaultGC

Returns the context that the library uses
================
*/
StGC *GC_getDefaultGC(void)
{
    return pDefaultGC;
}
