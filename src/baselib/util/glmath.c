// glmath.c -- matrices like those of OpenGL, and cutting triangles off at the six sides of the view

#include "common.h"

const StClipPlane clipplane[6] = {
    { 32, 2, -1.0f },
    { 16, 2, 1.0f },
    { 8, 1, -1.0f },
    { 4, 1, 1.0f },
    { 2, 0, -1.0f },
    { 1, 0, 1.0f }
};

/*
================
glFrustum

Writes the matrix of a view that gets wider with the distance, from its size at the distance near. As in OpenGL, except that z grows away from the
viewer and y grows downward.
================
*/
StMatrix *glFrustum(StMatrix *pm, float left, float right, float bottom, float top, float near, float far)
{
    pm->m00 = 2.0f * near / (right - left);
    pm->m01 = 0.0f;
    pm->m02 = 0.0f;
    pm->m03 = 0.0f;

    pm->m04 = 0.0f;
    pm->m05 = 2.0f * near / (bottom - top);
    pm->m06 = 0.0f;
    pm->m07 = 0.0f;

    pm->m08 = (right + left) / (right - left);
    pm->m09 = (top + bottom) / (bottom - top);
    pm->m10 = (far + near) / (far - near);
    pm->m11 = 1.0f;

    pm->m12 = 0.0f;
    pm->m13 = 0.0f;
    pm->m14 = -2.0f * far * near / (far - near);
    pm->m15 = 0.0f;
    return pm;
}

/*
================
glOrtho

Writes the matrix of a view that is equally wide at every distance
================
*/
StMatrix *glOrtho(StMatrix *pm, float left, float right, float bottom, float top, float near, float far)
{
    pm->m00 = 2.0f / (right - left);
    pm->m01 = 0.0f;
    pm->m02 = 0.0f;
    pm->m03 = 0.0f;

    pm->m04 = 0.0f;
    pm->m05 = 2.0f / (bottom - top);
    pm->m06 = 0.0f;
    pm->m07 = 0.0f;

    pm->m08 = 0.0f;
    pm->m09 = 0.0f;
    pm->m10 = 2.0f / (far - near);
    pm->m11 = 0.0f;

    pm->m12 = -(right + left) / (right - left);
    pm->m13 = -(top + bottom) / (bottom - top);
    pm->m14 = -(far + near) / (far - near);
    pm->m15 = 1.0f;
    return pm;
}

/*
================
glViewport

Writes the matrix that stretches the view, -1 to 1, to the screen: width by height pixels around xcenter, ycenter. The nearest point gets the depth zmax,
the farthest one 0.
================
*/
StMatrix *glViewport(StMatrix *vm, float width, float height, float zmax, float xcenter, float ycenter)
{
    vm->m00 = width * 0.5f;
    vm->m01 = 0.0f;
    vm->m02 = 0.0f;
    vm->m03 = 0.0f;

    vm->m04 = 0.0f;
    vm->m05 = height * 0.5f;
    vm->m06 = 0.0f;
    vm->m07 = 0.0f;

    vm->m08 = 0.0f;
    vm->m09 = 0.0f;
    vm->m10 = -(zmax * 0.5f);
    vm->m11 = 0.0f;

    vm->m12 = xcenter;
    vm->m13 = ycenter;
    vm->m14 = zmax * 0.5f;
    vm->m15 = 0.0f;    // guess: should be 1
    return vm;
}

/*
================
glViewportv

Writes the same as two vectors: the factors, and what to add behind them
================
*/
StVector4 *glViewportv(StVector4 *vp, float width, float height, float zmax, float xcenter, float ycenter)
{
    vp->x = width * 0.5f;
    vp->y = height * 0.5f;
    vp->z = -(zmax * 0.5f);
    vp->w = 0.0f;
    vp[1].x = xcenter;
    vp[1].y = ycenter;
    vp[1].z = zmax * 0.5f;
    vp[1].w = 0.0f;
    return vp;
}

/*
================
glGetClipflag

Returns which sides of the view a point lies outside of, as in `clipplane`: 1 and 2 for x, 4 and 8 for y, 0x10 and 0x20 for z
================
*/
u_int glGetClipflag(StVector4 *v)
{
    u_int cf;
    float vw;

    cf = 0;
    vw = fabs(v->w);
    if (v->z < -vw) {
        cf |= 0x20;
    }
    if (v->z > vw) {
        cf |= 0x10;
    }
    if (v->y < -vw) {
        cf |= 0x08;
    }
    if (v->y > vw) {
        cf |= 0x04;
    }
    if (v->x < -vw) {
        cf |= 0x02;
    }
    if (v->x > vw) {
        cf |= 0x01;
    }
    return cf;
}

/*
================
glGetIntersection

Works out the corner where the edge from sv1 to sv2 goes through a side of the view. n says which of x, y and z has the side, sgn whether it is at w or at
-w.
================
*/
StScisVertex *glGetIntersection(StScisVertex *a, StScisVertex *sv1, StScisVertex *sv2, int n, float sgn)
{
    StVector4 *c1 = &sv1->rgba;
    StVector4 *c2 = &sv2->rgba;
    StVector4 *t1 = &sv1->uv;
    StVector4 *t2 = &sv2->uv;
    StVector4 vdf = (StVector4) { sv2->v.x - sv1->v.x, sv2->v.y - sv1->v.y, sv2->v.z - sv1->v.z, sv2->v.w - sv1->v.w };
    StVector4 cdf = (StVector4) { c2->x - c1->x, c2->y - c1->y, c2->z - c1->z, c2->w - c1->w };
    StVector4 tdf = (StVector4) { t2->x - t1->x, t2->y - t1->y, t2->z - t1->z, t2->w - t1->w };
    float cl1 = sgn * sv1->v.w;
    float cl2 = sgn * sv2->v.w;
    float dist1 = fabs(((float *) &sv1->v)[n] - cl1);
    float t = fabs(((float *) &sv2->v)[n] - cl2);

    t = dist1 / (dist1 + t);

    a->v.x = sv1->v.x + vdf.x * t;
    a->v.y = sv1->v.y + vdf.y * t;
    a->v.z = sv1->v.z + vdf.z * t;
    a->v.w = sv1->v.w + vdf.w * t;

    a->rgba.x = c1->x + cdf.x * t;
    a->rgba.y = c1->y + cdf.y * t;
    a->rgba.z = c1->z + cdf.z * t;
    a->rgba.w = c1->w + cdf.w * t;

    a->uv.x = t1->x + tdf.x * t;
    a->uv.y = t1->y + tdf.y * t;
    a->uv.z = t1->z + tdf.z * t;
    a->uv.w = t1->w + tdf.w * t;
    return a;
}

/*
================
glClipPolygon

Cuts off what a triangle has outside of the view, and writes the polygon that is left: up to 9 corners, or none. `n` is their number.
================
*/
StScisPoly *glClipPolygon(StScisPoly *wp, StScisVertex *p1, StScisVertex *p2, StScisVertex *p3)
{
    StScisPoly pl[2];
    int buf;
    int ii;
    int jj;
    StScisPoly *plnow;
    StScisPoly *plnext;
    const StClipPlane *cpp;
    StScisVertex *sv2;
    u_int cf1;
    u_int cf2;

    buf = 0;
    pl[0].sv[0] = *p1;
    pl[0].sv[1] = *p2;
    pl[0].sv[2] = *p3;
    pl[0].n = 3;

    for (ii = 0; ii < 6; ii++) {
        plnow = &pl[buf];
        plnext = &pl[!buf];
        cpp = &clipplane[ii];
        plnow->sv[plnow->n] = plnow->sv[0];
        plnext->n = 0;

        for (jj = 0; jj < plnow->n; jj++) {
            sv2 = &plnow->sv[jj + 1];
            cf1 = glGetClipflag(&plnow->sv[jj].v);
            cf2 = glGetClipflag(&sv2->v);
            if (cf1 & cpp->clipflag) {
                if (!(cf2 & cpp->clipflag)) {
                    glGetIntersection(&plnext->sv[plnext->n++], sv2, &plnow->sv[jj], cpp->reg, cpp->sgn);
                }
            } else if (cf2 & cpp->clipflag) {
                plnext->sv[plnext->n++] = plnow->sv[jj];
                glGetIntersection(&plnext->sv[plnext->n++], &plnow->sv[jj], sv2, cpp->reg, cpp->sgn);
            } else {
                plnext->sv[plnext->n++] = plnow->sv[jj];
            }
        }
        buf = !buf;
    }

    wp->n = pl[buf].n;
    for (ii = 0; ii < pl[buf].n; ii++) {
        wp->sv[ii] = pl[buf].sv[ii];
    }
    return wp;
}

/*
================
vuFogpara

Works out the four numbers that vector unit 1 needs for the fog: fogmin and fogmax are the ends of its range, fognear and fogfar the distances
================
*/
StVector4 *vuFogpara(StVector4 *fv, float fogmin, float fogmax, float fognear, float fogfar)
{
    fv->x = fogmin;
    fv->y = fogmax;
    fv->z = ((fogmin - fogmax) * (fogfar + fognear) / (fogfar - fognear) + (fogmin + fogmax)) * 0.5f;
    fv->w = fogfar * fognear * (fogmax - fogmin) / (fogfar - fognear);
    return fv;
}
