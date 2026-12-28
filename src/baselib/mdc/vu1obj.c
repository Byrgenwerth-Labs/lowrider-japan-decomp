// vu1obj.c -- models as packets for vector unit 1: blending two shapes, counting vertices, and normals for reflections and smooth seams

#include "common.h"

int set_dic_cnt;

/*
================
Vu1obj_mime

Morphs the vertex positions of vu_obj1 toward vu_obj2 by the weight mime (from 0.0 to 2.0) and writes the result into vu_obj0.
Returns 0 on success, or -1 if the sizes of vu_obj0 and vu_obj2 differ or mime is out of range.
================
*/
int Vu1obj_mime(StVu1ObjHd *vu_obj0, StVu1ObjHd *vu_obj1, StVu1ObjHd *vu_obj2, float mime)
{
    u_int *obj0 = (u_int *) (vu_obj0 + 1);
    u_int *obj1 = (u_int *) (vu_obj1 + 1);
    u_int *obj2 = (u_int *) (vu_obj2 + 1);
    int idx;
    int data_size = vu_obj1->size >> 4;
    int vert_num;
    int ii;
    float *pF0;
    float *pF1;
    float *pF2;

    if (vu_obj0->size != vu_obj2->size) {
        return -1;
    }
    if (mime < 0.0f) {
        return -1;
    }
    if (mime > 2.0f) {
        return -1;
    }

    idx = 1;
    while (1) {
        if ((idx >> 2) >= data_size) {
            break;
        }
        if (obj1[idx + 8] == 0x30000000) {
            idx += 22;
        } else {
            if (obj1[idx] == 0x30000000) {
                idx += 5;
            }
            vert_num = (obj1[idx + 3] >> 16) & 0xFF;
            idx += 4;
            idx += vert_num * 4;
        }

        vert_num = (obj1[idx + 3] >> 16) & 0xFF;
        idx += 4;

        pF0 = (float *) &obj0[idx];
        pF1 = (float *) &obj1[idx];
        pF2 = (float *) &obj2[idx];
        for (ii = 0; ii < (vert_num >> 1) * 3; ii++) {
            pF0[ii] = pF1[ii] + (pF2[ii] - pF1[ii]) * mime;
        }

        idx += vert_num * 3;
        if (obj1[idx + 1] == 0x50505050) {
            idx += 4;
            idx += vert_num;
        }
        idx++;
    }

    return 0;
}

/*
================
HndVu1Obj_init

Attaches a VU1 object handle to vu1_obj and resets its strip, polygon, vertex, color, and normal indices to 0
================
*/
void HndVu1Obj_init(StHndVu1Obj *hnd, int *vu1_obj)
{
    hnd->pVu1Obj = vu1_obj;
    hnd->idx_strip = hnd->idx_poly = hnd->idx_vert = hnd->idx_color = hnd->idx_normal = 0;
}

/*
================
Vu1obj_reflectNormal

Blends each vertex normal of vu_obj0 toward the transformed vertex direction using weight brend, then rotates it back to local space.
Always returns 0.
================
*/
int Vu1obj_reflectNormal(StVu1ObjHd *vu_obj0, StMatrix *mat, float brend)
{
    int data_size = vu_obj0->size >> 4;
    u_int *iptr = (u_int *) (vu_obj0 + 1);
    int idx;
    int vert_num;
    int normal_fnum;
    int ii;
    float *pFV;
    float *pFN;
    StVector4 vec4;
    StMatrix inv;
    StMatrix mat_calc;
    StMatrix oya2;
    StVector4 *oya2x = (StVector4 *) &oya2.m00;
    StVector4 *oya2y = (StVector4 *) &oya2.m04;
    StVector4 *oya2z = (StVector4 *) &oya2.m08;

    sceVu0CopyMatrix((sceVu0FVECTOR *) &mat_calc, (sceVu0FVECTOR *) mat);
    oya2 = mat_calc;
    sceVu0Normalize(&oya2x->x, &oya2x->x);
    sceVu0Normalize(&oya2y->x, &oya2y->x);
    sceVu0Normalize(&oya2z->x, &oya2z->x);
    oya2.m12 = 0.0f;
    oya2.m13 = 0.0f;
    oya2.m14 = 0.0f;
    sceVu0TransposeMatrix((sceVu0FVECTOR *) &inv, (sceVu0FVECTOR *) &oya2);

    data_size = (data_size - 1) << 2;
    idx = 1;
    while (1) {
        if (idx >= data_size) {
            break;
        }
        if (iptr[idx + 8] == 0x30000000) {
            idx += 22;
        } else {
            if (iptr[idx] == 0x30000000) {
                idx += 5;
            }
            vert_num = (iptr[idx + 3] >> 16) & 0xFF;
            idx += 8;
            idx += vert_num * 4;
        }

        vert_num = (iptr[idx + 3] >> 16) & 0xFF;
        idx += 4;

        normal_fnum = (vert_num >> 1) * 3;
        pFV = (float *) &iptr[idx];
        pFN = (float *) (iptr + idx + normal_fnum);
        for (ii = 0; ii < normal_fnum; ii += 3) {
            vec4.x = pFV[ii];
            vec4.y = pFV[ii + 1];
            vec4.z = pFV[ii + 2];
            vec4.w = 1.0f;
            sceVu0Normalize(&vec4.x, &vec4.x);
            sceVu0ApplyMatrix(&vec4.x, (sceVu0FVECTOR *) mat, &vec4.x);
            sceVu0Normalize(&vec4.x, &vec4.x);

            vec4.x = pFN[ii] * (1.0f - brend) + vec4.x * brend;
            vec4.y = pFN[ii + 1] * (1.0f - brend) + vec4.y * brend;
            vec4.z = pFN[ii + 2] * (1.0f - brend) + vec4.z * brend;
            sceVu0ApplyMatrix(&vec4.x, (sceVu0FVECTOR *) &inv, &vec4.x);
            sceVu0Normalize(&vec4.x, &vec4.x);
            pFN[ii] = vec4.x;
            pFN[ii + 1] = vec4.y;
            pFN[ii + 2] = vec4.z;
        }

        idx += vert_num * 3;
        if (iptr[idx + 1] == 0x50505050) {
            idx += 4;
            idx += vert_num;
        }
        idx++;
    }

    return 0;
}

/*
================
Vu1obj_getNumVertex

Counts and returns the total number of vertices across all strips in vu_obj0
================
*/
int Vu1obj_getNumVertex(StVu1ObjHd *vu_obj0)
{
    int data_size = vu_obj0->size >> 4;
    u_int *iptr = (u_int *) (vu_obj0 + 1);
    int idx;
    int vert_num;
    int vertex_cnt;

    data_size = (data_size - 1) << 2;
    idx = 1;
    vertex_cnt = 0;
    while (1) {
        if (idx >= data_size) {
            break;
        }
        if (iptr[idx + 8] == 0x30000000) {
            idx += 22;
        } else {
            if (iptr[idx] == 0x30000000) {
                idx += 5;
            }
            vert_num = (iptr[idx + 3] >> 16) & 0xFF;
            idx += 8;
            idx += vert_num * 4;
        }

        vert_num = (iptr[idx + 3] >> 16) & 0xFF;
        idx += 4;

        vertex_cnt += vert_num >> 1;

        idx += vert_num * 3;
        if (iptr[idx + 1] == 0x50505050) {
            idx += 4;
            idx += vert_num;
        }
        idx++;
    }

    return vertex_cnt;
}

/*
================
Vu1obj_addNormalDic

Appends the transformed vertices and normals of vu_obj0 to the normal dictionary ptNsort starting at index num_nsort, linking each vertex to the
latest prior entry within 0.2 units on each axis.
Returns the number of entries added.
================
*/
int Vu1obj_addNormalDic(StVu1ObjHd *vu_obj0, StMatrix *mat, StNormalSort *ptNsort, int num_nsort)
{
    int add = 0;
    int data_size = vu_obj0->size >> 4;
    u_int *iptr = (u_int *) (vu_obj0 + 1);
    int idx;
    int vert_num;
    int normal_fnum;
    int ii;
    int kk;
    float *pFV;
    float *pFN;
    StVector4 vec4;
    int num_sortdata = num_nsort;
    StMatrix rmat;

    sceVu0CopyMatrix((sceVu0FVECTOR *) &rmat, (sceVu0FVECTOR *) mat);
    rmat.m12 = 0.0f;
    rmat.m13 = 0.0f;
    rmat.m14 = 0.0f;

    data_size = (data_size - 1) << 2;
    idx = 1;
    while (1) {
        if (idx >= data_size) {
            break;
        }
        if (iptr[idx + 8] == 0x30000000) {
            idx += 22;
        } else {
            if (iptr[idx] == 0x30000000) {
                idx += 5;
            }
            vert_num = (iptr[idx + 3] >> 16) & 0xFF;
            idx += 8;
            idx += vert_num * 4;
        }

        vert_num = (iptr[idx + 3] >> 16) & 0xFF;
        idx += 4;

        normal_fnum = (vert_num >> 1) * 3;
        pFV = (float *) &iptr[idx];
        pFN = (float *) (iptr + idx + normal_fnum);
        for (ii = 0; ii < normal_fnum; ii += 3) {
            vec4.x = pFV[ii];
            vec4.y = pFV[ii + 1];
            vec4.z = pFV[ii + 2];
            vec4.w = 1.0f;
            sceVu0ApplyMatrix(&vec4.x, (sceVu0FVECTOR *) mat, &vec4.x);

            ptNsort[num_sortdata].next = NULL;
            for (kk = num_sortdata - 1; kk >= 0; kk--) {
                if (fabsf(ptNsort[kk].vert.x - vec4.x) < 0.2f
                        && fabsf(ptNsort[kk].vert.y - vec4.y) < 0.2f
                        && fabsf(ptNsort[kk].vert.z - vec4.z) < 0.2f) {
                    ptNsort[num_sortdata].next = &ptNsort[kk];
                    break;
                }
            }

            ptNsort[num_sortdata].vert.x = vec4.x;
            ptNsort[num_sortdata].vert.y = vec4.y;
            ptNsort[num_sortdata].vert.z = vec4.z;

            vec4.x = pFN[ii];
            vec4.y = pFN[ii + 1];
            vec4.z = pFN[ii + 2];
            sceVu0ApplyMatrix(&vec4.x, (sceVu0FVECTOR *) &rmat, &vec4.x);
            sceVu0Normalize(&vec4.x, &vec4.x);

            ptNsort[num_sortdata].normal.x = vec4.x;
            ptNsort[num_sortdata].normal.y = vec4.y;
            ptNsort[num_sortdata].normal.z = vec4.z;
            ptNsort[num_sortdata].id = num_sortdata;
            num_sortdata++;
            add++;
        }

        idx += vert_num * 3;
        if (iptr[idx + 1] == 0x50505050) {
            idx += 4;
            idx += vert_num;
        }
        idx++;
    }

    return add;
}

/*
================
Vu1obj_calcNormalDic

Averages the normals across each linked group of coincident vertices in ptNsort (or normalizes standalone entries) in place.
Always returns 1.
================
*/
int Vu1obj_calcNormalDic(StNormalSort *ptNsort, int num_nsort_max)
{
    int kk;
    StVector4 vec4;
    StNormalSort *pNS;
    int num;

    for (kk = 0; kk < num_nsort_max; kk++) {
        ptNsort[kk].is_calc = 0;
    }
    for (kk = num_nsort_max - 1; kk >= 0; kk--) {
        pNS = &ptNsort[kk];
        if (pNS->is_calc == 0) {
            num = 0;
            vec4 = *(StVector4 *) fvZero;
            while (pNS) {
                sceVu0AddVector(&vec4.x, &vec4.x, &pNS->normal.x);
                num++;
                pNS->is_calc = 1;
                pNS = pNS->next;
            }
            if (num > 1) {
                sceVu0ScaleVector(&vec4.x, &vec4.x, 1.0f / num);
                pNS = &ptNsort[kk];
                while (pNS) {
                    pNS->normal.x = vec4.x;
                    pNS->normal.y = vec4.y;
                    pNS->normal.z = vec4.z;
                    pNS = pNS->next;
                }
            } else {
                sceVu0Normalize(&vec4.x, &vec4.x);
                ptNsort[kk].normal.x = vec4.x;
                ptNsort[kk].normal.y = vec4.y;
                ptNsort[kk].normal.z = vec4.z;
            }
        }
    }

    return 1;
}

/*
================
Vu1obj_setNormalDicReset

Resets the dictionary cursor used by Vu1obj_setNormalDic() back to 0
================
*/
void Vu1obj_setNormalDicReset(void)
{
    set_dic_cnt = 0;
}

/*
================
Vu1obj_setNormalDic

Writes smoothed normals from ptNsort back into vu_obj0 in local space, advancing the shared cursor set_dic_cnt for each vertex.
Returns the number of normals written.
================
*/
int Vu1obj_setNormalDic(StVu1ObjHd *vu_obj0, StMatrix *mat, StNormalSort *ptNsort, int num_nsort_max)
{
    int data_size = vu_obj0->size >> 4;
    u_int *iptr = (u_int *) (vu_obj0 + 1);
    int idx;
    int vert_num;
    int normal_fnum;
    int ii;
    float *pFN;
    StVector4 vec4;
    StMatrix inv;
    StMatrix oya2;
    int bingo = 0;
    StVector4 *oya2x = (StVector4 *) &oya2.m00;
    StVector4 *oya2y = (StVector4 *) &oya2.m04;
    StVector4 *oya2z = (StVector4 *) &oya2.m08;

    sceVu0CopyMatrix((sceVu0FVECTOR *) &oya2, (sceVu0FVECTOR *) mat);
    sceVu0Normalize(&oya2x->x, &oya2x->x);
    sceVu0Normalize(&oya2y->x, &oya2y->x);
    sceVu0Normalize(&oya2z->x, &oya2z->x);
    oya2.m12 = 0.0f;
    oya2.m13 = 0.0f;
    oya2.m14 = 0.0f;
    sceVu0TransposeMatrix((sceVu0FVECTOR *) &inv, (sceVu0FVECTOR *) &oya2);

    data_size = (data_size - 1) << 2;
    idx = 1;
    vec4.w = 1.0f;
    while (1) {
        if (idx >= data_size) {
            break;
        }
        if (iptr[idx + 8] == 0x30000000) {
            idx += 22;
        } else {
            if (iptr[idx] == 0x30000000) {
                idx += 5;
            }
            vert_num = (iptr[idx + 3] >> 16) & 0xFF;
            idx += 8;
            idx += vert_num * 4;
        }

        vert_num = (iptr[idx + 3] >> 16) & 0xFF;
        idx += 4;

        normal_fnum = (vert_num >> 1) * 3;
        pFN = (float *) (iptr + idx + normal_fnum);
        for (ii = 0; ii < normal_fnum; ii += 3) {
            vec4.x = ptNsort[set_dic_cnt].normal.x;
            vec4.y = ptNsort[set_dic_cnt].normal.y;
            vec4.z = ptNsort[set_dic_cnt].normal.z;
            vec4.w = 1.0f;
            sceVu0ApplyMatrix(&vec4.x, (sceVu0FVECTOR *) &inv, &vec4.x);
            sceVu0Normalize(&vec4.x, &vec4.x);
            pFN[ii] = vec4.x;
            pFN[ii + 1] = vec4.y;
            pFN[ii + 2] = vec4.z;
            bingo++;
            set_dic_cnt++;
        }

        idx += vert_num * 3;
        if (iptr[idx + 1] == 0x50505050) {
            idx += 4;
            idx += vert_num;
        }
        idx++;
    }

    return bingo;
}
