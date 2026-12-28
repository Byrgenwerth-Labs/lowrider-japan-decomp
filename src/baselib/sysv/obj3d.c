// obj3d.c -- 3D objects: DMA packets for VU1, hierarchy, and transforms

#include "common.h"
#include "baselib/util/quaternion.h"

long envDefAlpha1[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), SCE_GS_ALPHA_1 };
long envDefAlpha2[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), SCE_GS_ALPHA_2 };
long envAlpha1_ADD[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0), SCE_GS_ALPHA_1 };
long envAlpha2_ADD[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_ALPHA(0, 2, 0, 1, 0), SCE_GS_ALPHA_2 };
long envAlpha1_DEC[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_ALPHA(2, 0, 0, 1, 0), SCE_GS_ALPHA_1 };
long envAlpha2_DEC[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_ALPHA(2, 0, 0, 1, 0), SCE_GS_ALPHA_2 };
long envPRMODECONT_0[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_PRMODECONT(0), SCE_GS_PRMODECONT };
long envPRMODECONT_1[4] = { SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, SCE_GS_SET_PRMODECONT(1), SCE_GS_PRMODECONT };

/*
================
Obj3D_init

Clears an object's fields to defaults, with unit scale and no textures, parent, or DMA work buffers
================
*/
void Obj3D_init(StObj3D *obj)
{
    obj->tex1_id = -1;
    obj->tex2_id = -1;
    obj->tex1_grp = 0;
    obj->tex2_grp = 0;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->pallet1 = 0;
    obj->pallet2 = 0;
    obj->flag = 0;
    obj->alpha1 = 0;
    obj->alpha2 = 0;
    obj->forth_prim_set = 0;
    obj->forth_prim_mask = 0x7F8;
    obj->forth_func = 0;
    obj->size = 0;
    obj->pEntryWork[0] = obj->pEntryWork[1] = NULL;
    obj->pShadowEntryWork[0] = obj->pShadowEntryWork[1] = NULL;
    obj->next = NULL;
    obj->oya_obj = NULL;
    obj->my_id = -1;
}

/*
================
Obj3D_setFunc

Does nothing
================
*/
void Obj3D_setFunc(StObj3D *obj)
{
}

/*
================
Obj3D_getTag

Returns the object's DMA tag for the current VIF1 double-buffer slot
================
*/
void *Obj3D_getTag(StObj3D *pObj)
{
    StEntryWork *pEntryWork;

    pEntryWork = pObj->pEntryWork[Vif1_order_id];

    return pEntryWork->dma_tag;
}

/*
================
Obj3D_getTagShadow

Returns the object's shadow DMA tag for the current VIF1 double-buffer slot
================
*/
void *Obj3D_getTagShadow(StObj3D *pObj)
{
    StEntryWork *pEntryWork;

    pEntryWork = pObj->pShadowEntryWork[Vif1_order_id];

    return pEntryWork->dma_tag;
}

/*
================
Obj3D_create

Allocates double-buffered work areas and builds the main and shadow-map DMA chains for the object's VU1 geometry.
Returns 1 on success, or 0 if allocation fails.
================
*/
int Obj3D_create(StObj3D *pObj)
{
    int ref_tbl = 3;
    int env_size = 0;
    int mem_size;
    char *cptr;
    QWdata *qptr;
    int ii;
    int kk;
    StDmaEnv *ptDma = ptrSprRam;
    int setup_size = 5;
    long alpha;
    int no_flush = 0;
    u_int *uptr;

    if (pObj->flag & 0x4000) {
        ref_tbl += 2;
        setup_size = 6;
    }
    if (pObj->flag & 0x08) {
        ref_tbl += 2;
    }
    if (pObj->flag & 0x200) {
        ref_tbl++;
    }
    if (pObj->flag & 0x80) {
        ref_tbl++;
        env_size += sizeof(StAlpha);
    }
    if (pObj->flag & 0x100) {
        ref_tbl++;
        env_size += sizeof(StAlpha);
    }

    if (ref_tbl == 3) {
        no_flush = 1;
    } else if (ref_tbl == 5 && (pObj->flag & 0x08)) {
        no_flush = 1;
    }
    if (no_flush) {
        ref_tbl++;
    }

    mem_size = ref_tbl * sizeof(QWdata) + env_size + sizeof(StEntryWork);
    pObj->EntryWorkSize = mem_size;

    for (ii = 0; ii < 2; ii++) {
        cptr = (char *) (pObj->pEntryWork[ii] = Qalloc(mem_size));
        // BUG: used before the test for NULL
        pObj->pEntryWork[ii]->alpha_env1 = NULL;
        pObj->pEntryWork[ii]->alpha_env2 = NULL;
        if (!cptr) {
            return 0;
        }

        cptr += sizeof(StEntryWork);
        qptr = pObj->pEntryWork[ii]->dma_tag = (QWdata *) cptr;
        cptr = (char *) (qptr + ref_tbl);
        DmaEnv_open(ptDma, qptr);

        if (pObj->flag & 0x200) {
            if (pObj->flag & 0x10000) {
                DmaEnv_entry(ptDma, envAlpha1_ADD, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
            } else if (pObj->flag & 0x40000) {
                DmaEnv_entry(ptDma, envAlpha1_DEC, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
            } else {
                DmaEnv_entry(ptDma, envDefAlpha1, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
            }
        } else if (pObj->flag & 0x80) {
            if (pObj->flag & 0x10000) {
                alpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, pObj->alpha1);
            } else if (pObj->flag & 0x40000) {
                alpha = SCE_GS_SET_ALPHA(2, 0, 2, 1, pObj->alpha1);
            } else {
                alpha = SCE_GS_SET_ALPHA(0, 1, 2, 1, pObj->alpha1);
            }
            DmaEnv_addAlpha1(ptDma, cptr, alpha);
            pObj->pEntryWork[ii]->alpha_env1 = (StAlpha *) cptr;
            cptr += sizeof(StAlpha);
        }

        if (pObj->flag & 0x100) {
            if (pObj->flag & 0x20000) {
                alpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, pObj->alpha2);
            } else if (pObj->flag & 0x80000) {
                alpha = SCE_GS_SET_ALPHA(2, 0, 2, 1, pObj->alpha2);
            } else {
                alpha = SCE_GS_SET_ALPHA(0, 1, 2, 1, pObj->alpha2);
            }
            DmaEnv_addAlpha2(ptDma, cptr, alpha);
            pObj->pEntryWork[ii]->alpha_env2 = (StAlpha *) cptr;
        }

        if (pObj->flag & 0x4000) {
            DmaEnv_entry(ptDma, envPRMODECONT_0, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
        }
        if (pObj->flag & 0x08) {
            DmaEnv_entryFunc(ptDma, ptConstantLight, 12, DMAENV_UNPACK | DMAENV_REF, 15);
        }
        if (no_flush) {
            DmaEnv_entry(ptDma, envPRMODECONT_1, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
        }

        pObj->pEntryWork[ii]->local_world[3][0] = 0.0f;
        pObj->pEntryWork[ii]->local_world[3][1] = 0.0f;
        pObj->pEntryWork[ii]->local_world[3][2] = 0.0f;
        pObj->pEntryWork[ii]->func.x = pObj->forth_func;
        pObj->pEntryWork[ii]->func.y = pObj->forth_prim_mask;
        pObj->pEntryWork[ii]->func.z = pObj->forth_prim_set;
        DmaEnv_entryFunc(ptDma, pObj->pEntryWork[ii], setup_size, DMAENV_UNPACK | DMAENV_REF, 32);
        DmaEnv_entryFunc(ptDma, pObj->pVu1Obj, pObj->size, DMAENV_MSCAL | DMAENV_REF, 2);

        if (pObj->flag & 0x4000) {
            DmaEnv_entry(ptDma, envPRMODECONT_1, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
        }
        if (pObj->flag & 0x08) {
            DmaEnv_entryFunc(ptDma, &tVifLtDefault[ii].light, 12, DMAENV_UNPACK | DMAENV_REF, 15);
        }
        DmaEnv_close(ptDma);

        ptDma = ptrSprRam;
        qptr = pObj->pEntryWork[ii]->shadowmap_dma_tag;
        DmaEnv_open(ptDma, qptr);
        DmaEnv_entryFunc(ptDma, pObj->pEntryWork[ii], 4, DMAENV_UNPACK | DMAENV_REF, 32);
        DmaEnv_entryFunc(ptDma, pObj->pVu1Obj, pObj->size, DMAENV_MSCAL | DMAENV_FLUSH | DMAENV_REF, 2);
        DmaEnv_close(ptDma);
    }

    uptr = (u_int *) pObj->pEntryWork[0]->dma_tag;
    for (kk = 0; kk < (mem_size >> 2); kk++, uptr++) {
        if (*uptr == (u_int) pObj->pVu1Obj) {
            pObj->pEntryWork[0]->vu1obj_set = (u_int *) pObj->pEntryWork[0]->dma_tag + kk;
            pObj->pEntryWork[1]->vu1obj_set = (u_int *) pObj->pEntryWork[1]->dma_tag + kk;
            break;
        }
    }

    return 1;
}

/*
================
Obj3D_createShadowObj

Allocates double-buffered shadow work areas and builds the untextured DMA chains for drawing the object's shadow.
Returns 1 on success, or 0 if allocation fails.
================
*/
int Obj3D_createShadowObj(StObj3D *pObj)
{
    char *cptr;
    int ii;
    int kk;
    StDmaEnv *ptDma = ptrSprRam;
    u_int *uptr;

    for (ii = 0; ii < 2; ii++) {
        pObj->pShadowEntryWork[ii] = Qalloc(sizeof(StEntryWork) + 5 * sizeof(QWdata));
        // BUG: used before the test for NULL
        pObj->pShadowEntryWork[ii]->alpha_env1 = NULL;
        if (!pObj->pShadowEntryWork[ii]) {
            return 0;
        }

        cptr = (char *) (pObj->pShadowEntryWork[ii] + 1);
        pObj->pShadowEntryWork[ii]->dma_tag = (QWdata *) cptr;
        DmaEnv_open(ptDma, cptr);

        DmaEnv_entry(ptDma, envPRMODECONT_0, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);

        pObj->pShadowEntryWork[ii]->local_world[3][0] = 0.0f;
        pObj->pShadowEntryWork[ii]->local_world[3][1] = 0.0f;
        pObj->pShadowEntryWork[ii]->local_world[3][2] = 0.0f;
        pObj->pShadowEntryWork[ii]->func.x = 1;
        pObj->pShadowEntryWork[ii]->func.y = 0x7E8;
        pObj->pShadowEntryWork[ii]->func.z = 0;
        DmaEnv_entryFunc(ptDma, pObj->pShadowEntryWork[ii], 6, DMAENV_UNPACK | DMAENV_REF, 32);
        DmaEnv_entryFunc(ptDma, pObj->pVu1Obj, pObj->size, DMAENV_MSCAL | DMAENV_REF, 2);

        DmaEnv_entry(ptDma, envPRMODECONT_1, 2, DMAENV_DIRECT | DMAENV_FLUSH | DMAENV_REF);
        DmaEnv_close(ptDma);
    }

    uptr = (u_int *) pObj->pShadowEntryWork[0]->dma_tag;
    for (kk = 0; kk < 60; kk++, uptr++) {
        if (*uptr == (u_int) pObj->pVu1Obj) {
            pObj->pShadowEntryWork[0]->vu1obj_set = (u_int *) pObj->pShadowEntryWork[0]->dma_tag + kk;
            pObj->pShadowEntryWork[1]->vu1obj_set = (u_int *) pObj->pShadowEntryWork[1]->dma_tag + kk;
            break;
        }
    }

    return 1;
}

/*
================
Obj3D_changeVu1Obj

Replaces the VU1 geometry pointer and quadword size in the current VIF1 buffer's DMA tag.
The one for the shadow goes wrong. Nothing in the game that runs calls the function: Obj3D_changeVu1ObjDB() does the work.
================
*/
void Obj3D_changeVu1Obj(StObj3D *pObj, void *vu1obj, u_int size)
{
    *pObj->pEntryWork[Vif1_order_id]->vu1obj_set = (u_int) vu1obj;
    pObj->pEntryWork[Vif1_order_id]->vu1obj_set[-1] = size | DMATAG_REF;

    // BUG: `=!` for `!=`. It sets the pointer to 1 and then uses it
    if (pObj->pShadowEntryWork[Vif1_order_id] =! NULL) {
        *pObj->pShadowEntryWork[Vif1_order_id]->vu1obj_set = (u_int) vu1obj;
        pObj->pShadowEntryWork[Vif1_order_id]->vu1obj_set[-1] = size | DMATAG_REF;
    }
}

/*
================
Obj3D_changeVu1ObjDB

Replaces the VU1 geometry pointer and quadword size in both double-buffered DMA tags
================
*/
void Obj3D_changeVu1ObjDB(StObj3D *pObj, void *vu1obj, u_int size)
{
    *pObj->pEntryWork[0]->vu1obj_set = (u_int) vu1obj;
    *pObj->pEntryWork[1]->vu1obj_set = (u_int) vu1obj;
    pObj->pEntryWork[0]->vu1obj_set[-1] = size | DMATAG_REF;
    pObj->pEntryWork[1]->vu1obj_set[-1] = size | DMATAG_REF;
}

/*
================
Obj3D_destroy

Frees the object's double-buffered main and shadow DMA work areas and clears their pointers.
Returns 1 on success, or 0 if a main work buffer is not allocated.
================
*/
int Obj3D_destroy(StObj3D *pObj)
{
    int ii;

    for (ii = 0; ii < 2; ii++) {
        if (!pObj->pEntryWork[ii]) {
            return 0;
        }
        Qfree(pObj->pEntryWork[ii]);
        pObj->pEntryWork[ii] = NULL;
        if (pObj->pShadowEntryWork[ii]) {
            Qfree(pObj->pShadowEntryWork[ii]);
        }
        pObj->pShadowEntryWork[ii] = NULL;
    }

    return 1;
}

/*
================
Obj3D_setTex1

Assigns the object's primary texture group and texture ID, and marks it if the texture is transferred dynamically rather than resident in GS memory
================
*/
void Obj3D_setTex1(StObj3D *pObj, int tex_grp, int tex)
{
    pObj->tex1_id = tex;
    pObj->tex1_grp = tex_grp;
    if (tex >= 0) {
        if (Image_getFlag(Image_getImage(tex_grp, tex)) & 1) {
            pObj->flag |= 0x800;
        }
    }
}

/*
================
Obj3D_setTex2

Assigns the object's secondary texture group and texture ID, and marks it if the texture is transferred dynamically rather than resident in GS memory
================
*/
void Obj3D_setTex2(StObj3D *pObj, int tex_grp, int tex)
{
    pObj->tex2_id = tex;
    pObj->tex2_grp = tex_grp;
    if (tex >= 0) {
        if (Image_getFlag(Image_getImage(tex_grp, tex)) & 1) {
            pObj->flag |= 0x1000;
        }
    }
}

/*
================
Obj3D_getEntriWork

Returns the object's main work buffer for the current VIF1 double-buffer slot
================
*/
StEntryWork *Obj3D_getEntriWork(StObj3D *pObj)
{
    return pObj->pEntryWork[Vif1_order_id];
}

/*
================
Obj3D_getShadowEntriWork

Returns the object's shadow work buffer for the current VIF1 double-buffer slot
================
*/
StEntryWork *Obj3D_getShadowEntriWork(StObj3D *pObj)
{
    return pObj->pShadowEntryWork[Vif1_order_id];
}

/*
================
Obj3D_getLocalWorldMatrix

Returns the object's local-to-world matrix for the current VIF1 double-buffer slot
================
*/
sceVu0FVECTOR *Obj3D_getLocalWorldMatrix(StObj3D *pObj)
{
    return pObj->pEntryWork[Vif1_order_id]->local_world;
}

/*
================
Obj3D_getShadowLocalWorldMatrix

Returns the object's shadow local-to-world matrix for the current VIF1 double-buffer slot
================
*/
sceVu0FVECTOR *Obj3D_getShadowLocalWorldMatrix(StObj3D *pObj)
{
    return pObj->pShadowEntryWork[Vif1_order_id]->local_world;
}

/*
================
Obj3D_makeLWM_F

Updates the object's local-to-world matrix and any uncalculated ancestors in its parent chain.
Marks each updated object so it is not recalculated until cleared.
================
*/
void Obj3D_makeLWM_F(StObj3D *obj)
{
    if (obj->flag & 0x80000000) {
        return;
    }
    if (obj->oya_obj) {
        if ((obj->oya_obj->flag & 0x80000000) == 0) {
            Obj3D_makeLWM_F(obj->oya_obj);
        }
    }
    Obj3D_calc3D(obj);
    obj->flag |= 0x80000000;
}

/*
================
Obj3D_makeLWM

Updates the object's local-to-world matrix after updating any uncalculated ancestors in its parent chain.
Unlike Obj3D_makeLWM_F, always recalculates the object itself and does not mark it as updated.
================
*/
void Obj3D_makeLWM(StObj3D *obj)
{
    if (obj->oya_obj) {
        if ((obj->oya_obj->flag & 0x80000000) == 0) {
            Obj3D_makeLWM(obj->oya_obj);
        }
    }
    Obj3D_calc3D(obj);
}

/*
================
Obj3D_getWorldPos

Updates the object's local-to-world matrix if needed and returns its world position
================
*/
StVector4 Obj3D_getWorldPos(StObj3D *obj)
{
    Obj3D_makeLWM_F(obj);
    return Obj3D_getPos(obj);
}

/*
================
Obj3D_calc3D

Computes the object's local-to-world matrix for the current VIF1 double-buffer slot from its rotation, scale, position, and parent.
Optionally faces the default camera when billboard flags are set, or offsets the result by the camera position.
================
*/
void Obj3D_calc3D(StObj3D *pObj)
{
    StEntryWork *pEntryWork = pObj->pEntryWork[Vif1_order_id];
    StVector4 eular;
    StVector4 fv;
    StEntryWork *pOyaEntryWork;

    if (pObj->flag & 0x40000000) {
        return;
    }

    if (pObj->flag & 0x40) {
        fv.x = pDefaultGC->camera.pos.x - pObj->pos.x;
        fv.z = pDefaultGC->camera.pos.z - pObj->pos.z;
        eular.x = 0.0f;
        eular.y = atan2f(fv.x, fv.z) + 0.01f + PI;
        eular.z = 0.0f;
        pObj->qrot = qtFromEuler(eular);
    }

    if (pObj->flag & 0x20) {
        fv.x = pDefaultGC->camera.pos.x - pObj->pos.x;
        fv.z = pDefaultGC->camera.pos.z - pObj->pos.z;
        fv.y = sqrtf(fv.x * fv.x + fv.z * fv.z);
        eular.x = atan2f(fv.y, pDefaultGC->camera.pos.y - pObj->pos.y);
        eular.y = atan2f(fv.x, fv.z) + PI;
        eular.z = 0.0f;
        qtFromEulerp(&pObj->qrot, &eular);
    }

    qtToMatrixp((StMatrix *) pEntryWork->local_world, &pObj->qrot);
    sceVu0ScaleVector(pEntryWork->local_world[0], pEntryWork->local_world[0], pObj->scale.x);
    sceVu0ScaleVector(pEntryWork->local_world[1], pEntryWork->local_world[1], pObj->scale.y);
    sceVu0ScaleVector(pEntryWork->local_world[2], pEntryWork->local_world[2], pObj->scale.z);
    pEntryWork->local_world[3][0] = pObj->pos.x;
    pEntryWork->local_world[3][1] = pObj->pos.y;
    pEntryWork->local_world[3][2] = pObj->pos.z;

    if (pObj->oya_obj) {
        pOyaEntryWork = pObj->oya_obj->pEntryWork[Vif1_order_id];
        if (pObj->flag & 0x20000000) {
            sceVu0CopyMatrix(pEntryWork->local_world, pOyaEntryWork->local_world);
        } else {
            sceVu0MulMatrix(pEntryWork->local_world, pOyaEntryWork->local_world, pEntryWork->local_world);
        }
    }

    if (pObj->flag & 0x2000) {
        pEntryWork->local_world[3][0] += pDefaultGC->camera.pos.x;
        pEntryWork->local_world[3][1] += pDefaultGC->camera.pos.y;
        pEntryWork->local_world[3][2] += pDefaultGC->camera.pos.z;
    }
}

/*
================
Obj3D_syncLocalMatrix

Copies the object's current local-to-world matrix into the other VIF1 double-buffer slot
================
*/
void Obj3D_syncLocalMatrix(StObj3D *pObj)
{
    StEntryWork *src = pObj->pEntryWork[Vif1_order_id];    // our name
    StEntryWork *dst = pObj->pEntryWork[Vif1_order_id ^ 1];    // our name

    sceVu0CopyMatrix(dst->local_world, src->local_world);
}

/*
================
Obj3D_copy_create

Copies an existing object's fields into pObj and allocates its own DMA work buffers
================
*/
void Obj3D_copy_create(StObj3D *pObj, StObj3D *pSrc)
{
    *pObj = *pSrc;
    Obj3D_create(pObj);
}

/*
================
Obj3D_set_objPos

Sets the object's local position
================
*/
void Obj3D_set_objPos(StObj3D *obj, float vx, float vy, float vz)
{
    obj->pos.x = vx;
    obj->pos.y = vy;
    obj->pos.z = vz;
}

/*
================
Obj3D_set_objRotZXY

Sets the object's rotation quaternion from X, Y, and Z angles in radians
================
*/
void Obj3D_set_objRotZXY(StObj3D *obj, float vx, float vy, float vz)
{
    obj->qrot = qtFromXYZ(vx, vy, vz);
}

/*
================
Obj3D_getPos

Returns the translation from the object's current local-to-world matrix.
The w component is left uninitialized.
================
*/
StVector4 Obj3D_getPos(StObj3D *pObj)
{
    StEntryWork *pEntryWork = pObj->pEntryWork[Vif1_order_id];
    StVector4 pos;

    pos.x = pEntryWork->local_world[3][0];
    pos.y = pEntryWork->local_world[3][1];
    pos.z = pEntryWork->local_world[3][2];

    return pos;
}

/*
================
Obj3D_setFixVal

Updates the fixed alpha value in both double-buffered alpha packets using the object's blend mode.
Returns 0 if the object has no alpha packet; otherwise what it returns is left to chance.
================
*/
int Obj3D_setFixVal(StObj3D *pObj, int fix_val)
{
    long alpha;

    if (!pObj->pEntryWork[Vif1_order_id]->alpha_env1) {
        return 0;
    }

    if (pObj->flag & 0x10000) {
        alpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, fix_val);
    } else if (pObj->flag & 0x40000) {
        alpha = SCE_GS_SET_ALPHA(2, 0, 2, 1, fix_val);
    } else {
        alpha = SCE_GS_SET_ALPHA(0, 1, 2, 1, fix_val);
    }

    DmaEnv_setAlpha(pObj->pEntryWork[0]->alpha_env1, alpha);
    DmaEnv_setAlpha(pObj->pEntryWork[1]->alpha_env1, alpha);
    // BUG: no return value
}

/*
================
Obj3D_set_objScale

Sets the object's local scale and hides it from drawing when all three components are zero
================
*/
void Obj3D_set_objScale(StObj3D *pObj, float vx, float vy, float vz)
{
    pObj->scale.x = vx;
    pObj->scale.y = vy;
    pObj->scale.z = vz;

    if (vx == 0.0f && vy == 0.0f && vz == 0.0f) {
        pObj->flag |= 0x10;
    } else {
        pObj->flag &= ~0x10;
    }
}
