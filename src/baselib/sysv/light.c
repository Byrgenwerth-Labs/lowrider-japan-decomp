// light.c -- the lights of a scene: three parallel ones, light from everywhere and point lights, and their packets for vector unit 1

#include "common.h"

StNormalLight tNLightConstant = { { 1.0f, 1.0f, 1.0f, 1.0f }, { { 0.0f } }, { { 0.0f } } };
StNormalLight tNLightShadow = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
    {
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    },
    {
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }
};
StVu1NormalLight tVifLtConstant = { { 0, 0, SCE_VIF1_SET_STCYCL(4, 4, 0), SCE_VIF1_SET_UNPACK(15, 12, 0x0C, 0) }, { { { 0.0f } }, { { 0.0f } }, { { 0.0f } } } };
StVu1NormalLight tVifLtShadow = {
    { 0, 0, SCE_VIF1_SET_STCYCL(4, 4, 0), SCE_VIF1_SET_UNPACK(15, 12, 0x0C, 0) },
    {
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        },
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        },
        {
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f, 1.0f }
        }
    }
};
void *ptConstantLight;

/*
================
LightSetting_setup

Prepares the two sets of parallel lights that never change: full light from everywhere, and none at all for shadows
================
*/
void LightSetting_setup(void)
{
    Vu1NLight_setGiftag(&tVifLtConstant);
    Vu1NLight_init(&tVifLtConstant.light, &tNLightConstant, 1.25f);
    ptConstantLight = &tVifLtConstant.light;
    Vu1NLight_setGiftag(&tVifLtShadow);
    Vu1NLight_init(&tVifLtShadow.light, &tNLightShadow, 1.25f);
}

/*
================
LightSetting_init

Empties a set of lights without freeing anything
================
*/
void LightSetting_init(StLightSetting *lt)
{
    memset(lt, 0, sizeof(StLightSetting));
    lt->flag = 1;
}

/*
================
LightSetting_create

Empties a set of lights and allocates plight_num point lights, together with the packets for vector unit 1
================
*/
void LightSetting_create(StLightSetting *lt, int plight_num)
{
    if (!(lt->flag & 0x01)) {
        LightSetting_init(lt);
    } else {
        LightSetting_destroy(lt);
    }

    lt->num_plight = plight_num;
    lt->flag |= 0x10;
    if (plight_num > 0) {
        lt->flag |= 0x12;
        if (plight_num > 1) {
            lt->flag |= 0x16;
        }
        lt->ptPoint_light = Qalloc(plight_num * sizeof(StPointLight));
    } else {
        lt->ptPoint_light = NULL;
    }
    LightSetting_create_Vu1data(lt);
}

/*
================
LightSetting_destroy

Frees the memory of a set of lights and empties it
================
*/
void LightSetting_destroy(StLightSetting *lt)
{
    if (lt->flag & 0x01) {
        if (lt->ptPoint_light) {
            Qfree(lt->ptPoint_light);
        }
        if (lt->vu1_nlight[0]) {
            Qfree(lt->vu1_nlight[0]);
        }
        if (lt->vu1_nlight[1]) {
            Qfree(lt->vu1_nlight[1]);
        }
        if (lt->vu1_plight[0]) {
            Qfree(lt->vu1_plight[0]);
        }
        if (lt->vu1_plight[1]) {
            Qfree(lt->vu1_plight[1]);
        }
        LightSetting_destroy_Vu1data(lt);    // BUG: frees the last four a second time
    }
    LightSetting_init(lt);
}

/*
================
LightSetting_destroy_Vu1data

Frees the packets for vector unit 1. Their addresses stay.
================
*/
void LightSetting_destroy_Vu1data(StLightSetting *lt)
{
    if (!(lt->flag & 0x01)) {
        LightSetting_init(lt);
    }
    if (lt->vu1_nlight[0]) {
        Qfree(lt->vu1_nlight[0]);
    }
    if (lt->vu1_nlight[1]) {
        Qfree(lt->vu1_nlight[1]);
    }
    if (lt->vu1_plight[0]) {
        Qfree(lt->vu1_plight[0]);
    }
    if (lt->vu1_plight[1]) {
        Qfree(lt->vu1_plight[1]);
    }
}

/*
================
LightSetting_create_Vu1data

Allocates the packets for vector unit 1, two of each kind, and writes their heads
================
*/
void LightSetting_create_Vu1data(StLightSetting *lt)
{
    if (!(lt->flag & 0x01)) {
        LightSetting_init(lt);
    }

    lt->vu1_nlight[0] = Qalloc(sizeof(StVu1NormalLight));
    lt->vu1_nlight[1] = Qalloc(sizeof(StVu1NormalLight));
    Vu1NLight_setGiftag(lt->vu1_nlight[0]);
    Vu1NLight_setGiftag(lt->vu1_nlight[1]);
    if (!(lt->flag & 0x06)) {
        return;
    }

    lt->vu1_plight[0] = Qalloc(sizeof(StVu1PointLight));
    lt->vu1_plight[1] = Qalloc(sizeof(StVu1PointLight));
    if (lt->flag & 0x04) {
        Vu1PLight_setGiftag(lt->vu1_plight[0], 2);
        Vu1PLight_setGiftag(lt->vu1_plight[1], 2);
        return;
    }
    Vu1PLight_setGiftag(lt->vu1_plight[0], 1);
    Vu1PLight_setGiftag(lt->vu1_plight[1], 1);
}

/*
================
SetNLight

Sets the direction of parallel light l_num, 0 to 2. It gets the length 1.
================
*/
void SetNLight(StLightSetting *lt, int l_num, float fx, float fy, float fz)
{
    lt->fvNLight[l_num][0] = fx;
    lt->fvNLight[l_num][1] = fy;
    lt->fvNLight[l_num][2] = fz;
    lt->fvNLight[l_num][3] = 0.0f;
    sceVu0Normalize(lt->fvNLight[l_num], lt->fvNLight[l_num]);
}

/*
================
SetNLightCol

Sets the colour of parallel light l_num, 0 to 2
================
*/
void SetNLightCol(StLightSetting *lt, int l_num, float fx, float fy, float fz)
{
    lt->fvNLightCol[l_num][0] = fx;
    lt->fvNLightCol[l_num][1] = fy;
    lt->fvNLightCol[l_num][2] = fz;
    lt->fvNLightCol[l_num][3] = 0.0f;
}

/*
================
SetPLightPos

Sets the place of point light l_num, if there are so many
================
*/
void SetPLightPos(StLightSetting *lt, int l_num, float fx, float fy, float fz)
{
    if (lt->num_plight >= l_num + 1) {
        lt->ptPoint_light[l_num].fvPosition[0] = fx;
        lt->ptPoint_light[l_num].fvPosition[1] = fy;
        lt->ptPoint_light[l_num].fvPosition[2] = fz;
        lt->ptPoint_light[l_num].fvPosition[3] = 0.0f;
    }
}

/*
================
SetPLightCol

Sets the colour of point light l_num, if there are so many
================
*/
void SetPLightCol(StLightSetting *lt, int l_num, float fx, float fy, float fz)
{
    if (lt->num_plight >= l_num + 1) {
        lt->ptPoint_light[l_num].fvCol[0] = fx;
        lt->ptPoint_light[l_num].fvCol[1] = fy;
        lt->ptPoint_light[l_num].fvCol[2] = fz;
        lt->ptPoint_light[l_num].fvCol[3] = 0.0f;
    }
}

/*
================
SetAmbient

Sets the light that comes from everywhere
================
*/
void SetAmbient(StLightSetting *lt, float fx, float fy, float fz, float fa)
{
    lt->fvAmbient[0] = fx;
    lt->fvAmbient[1] = fy;
    lt->fvAmbient[2] = fz;
    lt->fvAmbient[3] = fa;
}

/*
================
Vu1NLight_setGiftag

Writes the head of a packet with parallel lights: it goes to address 15 of vector unit 1
================
*/
void Vu1NLight_setGiftag(StVu1NormalLight *vu1_lt)
{
    vu1_lt->giftag[0] = 0;
    vu1_lt->giftag[1] = SCE_VIF1_SET_FLUSHA(0);
    vu1_lt->giftag[2] = SCE_VIF1_SET_STCYCL(4, 4, 0);
    vu1_lt->giftag[3] = SCE_VIF1_SET_UNPACK(15, 12, 0x0C, 0);
}

/*
================
Vu1PLight_setGiftag

Writes the head of a packet with num point lights: it goes to address 27 of vector unit 1. The size is right for one light and for two.
================
*/
void Vu1PLight_setGiftag(StVu1PointLight *vu1_lt, int num)
{
    int trans_size;

    trans_size = 2 << num;
    vu1_lt->giftag[0] = 0;
    vu1_lt->giftag[1] = SCE_VIF1_SET_FLUSHA(0);
    vu1_lt->giftag[2] = SCE_VIF1_SET_STCYCL(4, 4, 0);
    vu1_lt->giftag[3] = SCE_VIF1_SET_UNPACK(27, trans_size, 0x0C, 0);
}

/*
================
Vu1NLight_init

Works out the matrices of the parallel lights for vector unit 1. The colours for highlights are specular_rate times the ordinary ones.
================
*/
void Vu1NLight_init(StVu1NLight *light, StNormalLight *nlight, float specular_rate)
{
    int ii;

    sceVu0NormalLightMatrix(light->fmNLight, nlight->fvNlight[0], nlight->fvNlight[1], nlight->fvNlight[2]);
    sceVu0LightColorMatrix(light->fmNLightColor, nlight->fvNlightCol[0], nlight->fvNlightCol[1], nlight->fvNlightCol[2], nlight->fvAmbient);
    for (ii = 0; ii < 3; ii++) {
        light->fmNLightColor[ii][3] = 0.0f;
        sceVu0ScaleVector(light->fmSpeculartColor[ii], light->fmNLightColor[ii], specular_rate);
    }
    sceVu0CopyVector(light->fmSpeculartColor[3], nlight->fvAmbient);
}
