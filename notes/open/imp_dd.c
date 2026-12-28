// imp_dd (prog/test/3lr_car.c, 272 bytes): 20 of 72 instructions differ, the registers of the loop
//
// OPEN: the original has something in front of the loop, on lines 1373 to 1384, that leaves no code. It begins a new block for the compiler: the
// loop's two registers are set behind the last qtMultiply and are those of `imp` and `dd_obj`, which are free by then. Without it the compiler sets
// them at the top of the function and needs two more. Each of these gives all 72 instructions and the same records there, so nothing shows which
// it was:
//
//     for (ii = 0; ii < 0; ii++) { ... }        for (ii = 3; ii < 3; ii++) { ... }        while (0) { ... }        do { } while (0);
//     if (0) { for (ii = 0; ii < 3; ii++) { ... } }        for (;;) { break; }        for (ii = 0; ii < 2; ii++) { break; }
//
// These don't: nothing, `if (0) { ... }` without a loop in it, an `if` or a `switch` with nothing in it, a loop of one or four rounds with nothing
// in it.
/*
================
imp_dd

Draws two of the test objects, one of them at the car's centre of weight
================
*/
void imp_dd(StImpara *imp)
{
    int ii;

    dd_obj[4].pos.x = imp->hop_center.x;
    dd_obj[4].pos.y = imp->hop_center.y;
    dd_obj[4].pos.z = imp->hop_center.z;

    dd_obj[4].qrot = qtMultiply(imp->rot_spd, dd_obj[0].qrot);
    dd_obj[4].qrot = qtMultiply(imp->rot_spd, dd_obj[0].qrot);
    dd_obj[4].qrot = qtMultiply(imp->rot_spd, dd_obj[0].qrot);
    dd_obj[4].qrot = qtMultiply(imp->rot_spd, dd_obj[0].qrot);
    dd_obj[4].qrot = qtMultiply(imp->rot_spd, dd_obj[0].qrot);

    for (ii = 3; ii < 5; ii++) {
        Obj3D_calc3D(&dd_obj[ii]);
        Vif1_entryObj3D(&dd_obj[ii]);
    }
}
