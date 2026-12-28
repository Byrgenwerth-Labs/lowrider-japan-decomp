// zoom_front_camera (prog/5game/5cameffect.c, 400 bytes): 43 of 100 instructions differ; it matches with a statement whose content can't be seen
//
// OPEN: a statement with a condition on `nowPer` is missing at the top. The records have `nowPer` in a register, the lines 216 to 233 between `upv` and `t1pos` leave room for it,
// and boolet_camera() works out a `nowPer` in the same way. Without a value of it that a condition changes 43 of 100 instructions differ: the
// compiler gives the registers out as for a function with a second block there. With `if (nowPer > 1.0f) { nowPer = 1.0f; }`, `if (nowPer < 0.0f) {
// nowPer = 0.0f; }` and `if (nowPer < 0.0f) { nowPer = -nowPer; }` all instructions and records agree, so which of them stood there can't be seen.
/*
================
zoom_front_camera

Sinks slowly from where the camera is and looks at a point above the front of a car.
================
*/
static void zoom_front_camera(int playerID)
{
    float *vec1 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 4);
    float *vec2 = (float *) GetEdgePositionOfCarobj(GetCarObject(playerID), 5);
    float *vec3 = (float *) GetModelPositionOfCarobj(GetCarObject(playerID));
    StVector4 upv = { 0.0f, 1.0f, 0.0f, 1.0f };
    StVector4 pos;
    StVector4 p1pos;
    StVector4 t1pos;
    StVector4 t2pos;
    StVector4 tmpos;
    StVector4 target;
    float nowPer;

    t1pos.y = vec1[1] * 100.0f;
    t1pos.x = vec1[0] * 100.0f;
    t1pos.z = vec1[2] * 100.0f;
    t2pos.y = vec2[1] * 100.0f;
    t2pos.x = vec2[0] * 100.0f;
    t2pos.z = vec2[2] * 100.0f;
    tmpos.y = vec3[1] * 100.0f;
    tmpos.x = vec3[0] * 100.0f;
    tmpos.z = vec3[2] * 100.0f;
    p1pos.x = t1pos.x + t2pos.x;
    p1pos.z = t1pos.z + t2pos.z;
    p1pos.y = t1pos.y + t2pos.y;
    sceVu0InterVector(&target.x, &t1pos.x, &t2pos.x, 0.5f);
    target.y -= 150.0f;
    pos.x = pDefaultGC->camera.pos.x;
    pos.z = pDefaultGC->camera.pos.z;
    pos.y = pDefaultGC->camera.pos.y;
    pos.y += 10.0f;
    move_cam_pos(&pDefaultGC->camera.pos, &pos);
    cameraToTarget(&pDefaultGC->camera, pDefaultGC->camera.pos, target, upv);
}
