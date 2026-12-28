// gcamBaseCameraSet (baselib/sysv/gamecamera.c, 2152 bytes): 0 of 538 instructions differ, but 0x140 and 0x240 bytes of its place on the stack have no owner
//
// OPEN: The function's place on the stack has two gaps that no instruction uses: sp+0x30 to 0x16F, in the branch for the camera that follows the
// car (lines 118 to 144 have no code), and sp+0x5E0 to 0x81F, in the branch for the crane (lines 253 to 275 have none). Code that the compiler
// threw away stood there. A call of qtRotateVector() takes 0x90 bytes of the stack, so the second gap is exactly four of them, and the first two
// and 0x20 bytes more. `rel_vpos` and `yrot`, which the records have and nothing uses, belonged to it. Two arrays of these sizes, as below, give
// the original's code to the last byte, but they say nothing about what stood there; without them 267 of 538 instructions differ. A block under `if
// (0)` with two and four calls gives the place of all recorded variables as well.
/*
================
gcamBaseCameraSet

Moves a camera for this frame. pos and rot are the place and the direction of the car that it films. The one beside the road goes on to the next place
of its data as soon as that is nearer.
================
*/
void gcamBaseCameraSet(StGameCamera *gc, StVector4 pos, StQuat rot)
{
    if (gc->type == CAMERATYPE_BODY) {
        StCameraType_body *dt;
        StVector4 vpos;      // our name
        char room[0x140];    // our name
        StQuat qrot;         // our name

        dt = &gc->para.body;
        qrot = qtSlerp(dt->brot, rot, 0.5f);
        gc->base.rot = qtMultiply(qrot, dt->rel_rot);
        vpos = qtRotateVector(qrot, dt->rel_pos);
        sceVu0AddVector(&gc->base.pos.x, &pos.x, &vpos.x);
        dt->brot = rot;
    } else if (gc->type == CAMERATYPE_FIX) {
        StCameraType_fix *dt;
        float newdist;
        StVector4 sub;
        StVector4 nextsub;
        int next;
        int olddistflag;
        StVector3 *v3p;
        StVector4 nextv4;

        dt = &gc->para.fix;
        next = gc->number < gc->numbermax - 1 ? gc->number + 1 : 0;
        olddistflag = dt->distflag;
        v3p = GetReplayCamPos(gc->initdata, next);

        if (!dt->distflag) {
            sceVu0SubVector(&sub.x, &pos.x, &gc->base.pos.x);
            sceVu0MulVector(&sub.x, &sub.x, &sub.x);
            newdist = sqrtf(sub.x + sub.y + sub.z);
            if (newdist > dt->dist) {
                dt->distflag = 1;
            }
        }

        if (dt->distflag) {
            nextv4 = (StVector4) { v3p->x, v3p->y, v3p->z, 0.0f };
            if (olddistflag) {
                sceVu0SubVector(&sub.x, &pos.x, &gc->base.pos.x);
                sceVu0MulVector(&sub.x, &sub.x, &sub.x);
                newdist = sqrtf(sub.x + sub.y + sub.z);
            }
            sceVu0SubVector(&nextsub.x, &pos.x, &nextv4.x);
            sceVu0MulVector(&nextsub.x, &nextsub.x, &nextsub.x);
            if (sqrtf(nextsub.x + nextsub.y + nextsub.z) < newdist) {
                StCameraData cd;

                cd.type = CAMERATYPE_FIX;
                cd.first = nextv4;
                cd.second = dt->rel_target;
                cd.viewangle = gc->base.viewangle * 180.0f / PI;
                gcamDataSet(gc, &cd, pos, rot);
                gc->number = next;
            }
        }
        dt->dist = newdist;

        {
            StVector4 target;    // our name
            StVector4 campos;    // our name

            target = qtRotateVector(rot, dt->rel_target);
            sceVu0AddVector(&campos.x, &pos.x, &target.x);
            cameraToTarget(&gc->base, dt->fix_pos, campos, dt->downdir);
        }
    } else if (gc->type == CAMERATYPE_CRANE) {
        StCameraType_crane *dt;
        StVector4 campos;
        StVector4 target;
        StVector4 vpoint;
        StVector4 yaxis;
        StVector4 rotvpoint;
        StVector4 rel_vpos;    // unused
        StQuat yrot;           // unused
        StQuat oldrot;
        float newdist;

        dt = &gc->para.crane;
        oldrot = gc->base.rot;
        target = qtRotateVector(rot, dt->rel_target);
        sceVu0AddVector(&target.x, &pos.x, &target.x);
        sceVu0SubVector(&vpoint.x, &dt->vpos.x, &target.x);
        vpoint.w = 0.0f;
        newdist = sqrtf(vpoint.x * vpoint.x + vpoint.y * vpoint.y + vpoint.z * vpoint.z);
        if (dt->dist < newdist) {
            newdist = dt->dist;
        }
        sceVu0Normalize(&vpoint.x, &vpoint.x);
        sceVu0ScaleVector(&vpoint.x, &vpoint.x, newdist);
        sceVu0AddVector(&dt->vpos.x, &target.x, &vpoint.x);

        if (!dt->vrotflag) {
            yaxis = qtRotateVector(rot, (StVector4) { 0.0f, -1.0f, 0.0f, 0.0f });
            yaxis.w = dt->rotate;
            rotvpoint = qtRotateVector(qtFromAngleAxis(yaxis), vpoint);
            sceVu0AddVector(&rotvpoint.x, &target.x, &rotvpoint.x);
        } else {
            yaxis = (StVector4) { 0.0f, -1.0f, 0.0f, dt->rotate };
            rotvpoint = qtRotateVector(qtFromAngleAxis(yaxis), vpoint);
            sceVu0AddVector(&rotvpoint.x, &target.x, &rotvpoint.x);
        }
        {
            char room[0x240];    // our name
        }
        sceVu0AddVector(&campos.x, &rotvpoint.x, &dt->rel_pos.x);
        cameraToTarget(&gc->base, campos, target, dt->downdir);
        if (!dt->rotstepflag) {
            gc->base.rot = qtSlerp(oldrot, gc->base.rot, dt->rotstep);
        }
        dt->rotstepflag = 0;
    }
}
