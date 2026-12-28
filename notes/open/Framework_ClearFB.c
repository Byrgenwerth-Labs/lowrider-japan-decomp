// Framework_ClearFB (baselib/sysv/framework.c, 300 bytes): 4 of 75 instructions differ, the order of three stores
//
// OPEN: the three stores of line 183 come in the order clear0, clear1, rr, and behind those of line 185. With the statement as it stands here rr
// comes first and clear1 last. All orders of the three targets in one statement, in two and in three, in all three colours, differ in 2 to 40
// instructions (some 8,000 combinations). A second `fw->rr = rr;` behind the statement leaves 2 of 75, but nothing shows it. Declarations in front
// of the function change nothing.
/*
================
Framework_ClearFB

Clears both buffers of the screen with one colour, which is kept
================
*/
void Framework_ClearFB(StFramework *fw, int rr, int gg, int bb)
{
    sceGsSetDefDBuffDc(&fw->sceDB, fw->fb->pic_fmt, fw->fb->ww, fw->fb->hh, SCE_GS_ZGEQUAL, fw->fb->z_fmt, SCE_GS_CLEAR);
    fw->sceDB.clear0.rgbaq.R = fw->sceDB.clear1.rgbaq.R = fw->rr = rr;
    fw->sceDB.clear0.rgbaq.G = fw->sceDB.clear1.rgbaq.G = fw->gg = gg;
    fw->sceDB.clear0.rgbaq.B = fw->sceDB.clear1.rgbaq.B = fw->bb = bb;

    sceGsSetHalfOffset(&fw->sceDB.draw01, fw->ofs_x, fw->ofs_y, 0);
    sceGsSetHalfOffset2(&fw->sceDB.draw02, fw->ofs_x, fw->ofs_y, 0);
    FlushCache(0);
    sceGsSwapDBuffDc(&fw->sceDB, 0);

    sceGsSetHalfOffset(&fw->sceDB.draw11, fw->ofs_x, fw->ofs_y, 1);
    sceGsSetHalfOffset2(&fw->sceDB.draw12, fw->ofs_x, fw->ofs_y, 1);
    FlushCache(0);
    sceGsSwapDBuffDc(&fw->sceDB, 1);
    sceGsSetDefDBuffDc(&fw->sceDB, fw->fb->pic_fmt, fw->fb->ww, fw->fb->hh, SCE_GS_ZGEQUAL, fw->fb->z_fmt, fw->is_clear);
}
