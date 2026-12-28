// global.c -- the names of all files on the disc, the scenes, and the modes of the program: which one is running and which steps of it are done

#include "common.h"

StFName szFileName[399] = {
    { -1, -1, "256x128.ipu" },
    { -1, -1, "bg/aload01.bin" },
    { -1, -1, "bg/aload01.p64" },
    { -1, -1, "bg/effect.bin" },
    { -1, -1, "bg/effect.p64" },
    { -1, -1, "bg/flower.bin" },
    { -1, -1, "bg/flower.p64" },
    { -1, -1, "bg/gload01.bin" },
    { -1, -1, "bg/gload01.p64" },
    { -1, -1, "bg/home.bin" },
    { -1, -1, "bg/home.p64" },
    { -1, -1, "bg/loading.bin" },
    { -1, -1, "bg/loading.p64" },
    { -1, -1, "bg/memory.bin" },
    { -1, -1, "bg/memory.p64" },
    { -1, -1, "bg/paint.bin" },
    { -1, -1, "bg/paint.p64" },
    { -1, -1, "bg/parts.bin" },
    { -1, -1, "bg/parts.p64" },
    { -1, -1, "bg/props.bin" },
    { -1, -1, "bg/props.p64" },
    { -1, -1, "bg/stamp.bin" },
    { -1, -1, "bg/stamp.p64" },
    { -1, -1, "bg/titll.bin" },
    { -1, -1, "bg/titll.p64" },
    { -1, -1, "bg/waza.bin" },
    { -1, -1, "bg/waza.p64" },
    { -1, -1, "biginer/dance.bin" },
    { -1, -1, "biginer/dance.p64" },
    { -1, -1, "biginer/event.bin" },
    { -1, -1, "biginer/event.p64" },
    { -1, -1, "biginer/hop.bin" },
    { -1, -1, "biginer/hop.p64" },
    { -1, -1, "biginer/street.bin" },
    { -1, -1, "biginer/street.p64" },
    { -1, -1, "biginer/svisiter.bin" },
    { -1, -1, "biginer/svisiter.p64" },
    { -1, -1, "biginer/visitor.bin" },
    { -1, -1, "biginer/visitor.p64" },
    { -1, -1, "bshow1.pss" },
    { -1, -1, "bshow2.pss" },
    { -1, -1, "bshow3.pss" },
    { -1, -1, "bshow4.pss" },
    { -1, -1, "bshow5.pss" },
    { -1, -1, "car/imp61/black.p64" },
    { -1, -1, "car/imp61/blue.p64" },
    { -1, -1, "car/imp61/brown.p64" },
    { -1, -1, "car/imp61/green.p64" },
    { -1, -1, "car/imp61/imp61.bin" },
    { -1, -1, "car/imp61/lblue.p64" },
    { -1, -1, "car/imp61/lime.p64" },
    { -1, -1, "car/imp61/orange.p64" },
    { -1, -1, "car/imp61/pink.p64" },
    { -1, -1, "car/imp61/purple.p64" },
    { -1, -1, "car/imp61/red.p64" },
    { -1, -1, "car/imp61/silver.p64" },
    { -1, -1, "car/imp61/white.p64" },
    { -1, -1, "car/imp61/yellow.p64" },
    { -1, -1, "car/imp63/black.p64" },
    { -1, -1, "car/imp63/blue.p64" },
    { -1, -1, "car/imp63/brown.p64" },
    { -1, -1, "car/imp63/green.p64" },
    { -1, -1, "car/imp63/imp63.bin" },
    { -1, -1, "car/imp63/lblue.p64" },
    { -1, -1, "car/imp63/lime.p64" },
    { -1, -1, "car/imp63/orange.p64" },
    { -1, -1, "car/imp63/pink.p64" },
    { -1, -1, "car/imp63/purple.p64" },
    { -1, -1, "car/imp63/red.p64" },
    { -1, -1, "car/imp63/silver.p64" },
    { -1, -1, "car/imp63/white.p64" },
    { -1, -1, "car/imp63/yellow.p64" },
    { -1, -1, "car/imp64/black.p64" },
    { -1, -1, "car/imp64/blue.p64" },
    { -1, -1, "car/imp64/brown.p64" },
    { -1, -1, "car/imp64/green.p64" },
    { -1, -1, "car/imp64/imp64.bin" },
    { -1, -1, "car/imp64/lblue.p64" },
    { -1, -1, "car/imp64/lime.p64" },
    { -1, -1, "car/imp64/orange.p64" },
    { -1, -1, "car/imp64/pink.p64" },
    { -1, -1, "car/imp64/purple.p64" },
    { -1, -1, "car/imp64/red.p64" },
    { -1, -1, "car/imp64/silver.p64" },
    { -1, -1, "car/imp64/white.p64" },
    { -1, -1, "car/imp64/yellow.p64" },
    { -1, -1, "car/mimp59/black.p64" },
    { -1, -1, "car/mimp59/blue.p64" },
    { -1, -1, "car/mimp59/brown.p64" },
    { -1, -1, "car/mimp59/green.p64" },
    { -1, -1, "car/mimp59/lblue.p64" },
    { -1, -1, "car/mimp59/lime.p64" },
    { -1, -1, "car/mimp59/mimp59.bin" },
    { -1, -1, "car/mimp59/orange.p64" },
    { -1, -1, "car/mimp59/pink.p64" },
    { -1, -1, "car/mimp59/purple.p64" },
    { -1, -1, "car/mimp59/red.p64" },
    { -1, -1, "car/mimp59/silver.p64" },
    { -1, -1, "car/mimp59/white.p64" },
    { -1, -1, "car/mimp59/yellow.p64" },
    { -1, -1, "car/mural.bin" },
    { -1, -1, "car/mural.p64" },
    { -1, -1, "car/sidepnt.bin" },
    { -1, -1, "car/sidepnt.p64" },
    { -1, -1, "car/wheel1/g_bg_g.bin" },
    { -1, -1, "car/wheel1/g_bg_g.p64" },
    { -1, -1, "car/wheel1/g_bs_g.bin" },
    { -1, -1, "car/wheel1/g_bs_g.p64" },
    { -1, -1, "car/wheel1/g_g_g.bin" },
    { -1, -1, "car/wheel1/g_g_g.p64" },
    { -1, -1, "car/wheel1/g_g_k.bin" },
    { -1, -1, "car/wheel1/g_g_k.p64" },
    { -1, -1, "car/wheel1/g_g_s.bin" },
    { -1, -1, "car/wheel1/g_g_s.p64" },
    { -1, -1, "car/wheel1/g_k_g.bin" },
    { -1, -1, "car/wheel1/g_k_g.p64" },
    { -1, -1, "car/wheel1/g_k_k.bin" },
    { -1, -1, "car/wheel1/g_k_k.p64" },
    { -1, -1, "car/wheel1/g_kg_g.bin" },
    { -1, -1, "car/wheel1/g_kg_g.p64" },
    { -1, -1, "car/wheel1/g_ks_g.bin" },
    { -1, -1, "car/wheel1/g_ks_g.p64" },
    { -1, -1, "car/wheel1/g_s_g.bin" },
    { -1, -1, "car/wheel1/g_s_g.p64" },
    { -1, -1, "car/wheel1/g_s_s.bin" },
    { -1, -1, "car/wheel1/g_s_s.p64" },
    { -1, -1, "car/wheel1/k_g_g.bin" },
    { -1, -1, "car/wheel1/k_g_g.p64" },
    { -1, -1, "car/wheel1/k_g_k.bin" },
    { -1, -1, "car/wheel1/k_g_k.p64" },
    { -1, -1, "car/wheel1/k_k_g.bin" },
    { -1, -1, "car/wheel1/k_k_g.p64" },
    { -1, -1, "car/wheel1/normal.bin" },
    { -1, -1, "car/wheel1/normal.p64" },
    { -1, -1, "car/wheel1_1/k_K_K.bin" },
    { -1, -1, "car/wheel1_1/k_K_K.p64" },
    { -1, -1, "car/wheel1_1/k_k_s.bin" },
    { -1, -1, "car/wheel1_1/k_k_s.p64" },
    { -1, -1, "car/wheel1_1/k_s_k.bin" },
    { -1, -1, "car/wheel1_1/k_s_k.p64" },
    { -1, -1, "car/wheel1_1/k_s_s.bin" },
    { -1, -1, "car/wheel1_1/k_s_s.p64" },
    { -1, -1, "car/wheel1_1/s_bg_s.bin" },
    { -1, -1, "car/wheel1_1/s_bg_s.p64" },
    { -1, -1, "car/wheel1_1/s_bs_s.bin" },
    { -1, -1, "car/wheel1_1/s_bs_s.p64" },
    { -1, -1, "car/wheel1_1/s_g_g.bin" },
    { -1, -1, "car/wheel1_1/s_g_g.p64" },
    { -1, -1, "car/wheel1_1/s_g_s.bin" },
    { -1, -1, "car/wheel1_1/s_g_s.p64" },
    { -1, -1, "car/wheel1_1/s_k_k.bin" },
    { -1, -1, "car/wheel1_1/s_k_k.p64" },
    { -1, -1, "car/wheel1_1/s_k_s.bin" },
    { -1, -1, "car/wheel1_1/s_k_s.p64" },
    { -1, -1, "car/wheel1_1/s_kg_s.bin" },
    { -1, -1, "car/wheel1_1/s_kg_s.p64" },
    { -1, -1, "car/wheel1_1/s_ks_s.bin" },
    { -1, -1, "car/wheel1_1/s_ks_s.p64" },
    { -1, -1, "car/wheel1_1/s_s_g.bin" },
    { -1, -1, "car/wheel1_1/s_s_g.p64" },
    { -1, -1, "car/wheel1_1/s_s_k.bin" },
    { -1, -1, "car/wheel1_1/s_s_k.p64" },
    { -1, -1, "car/wheel1_1/s_s_s.bin" },
    { -1, -1, "car/wheel1_1/s_s_s.p64" },
    { -1, -1, "car/wheel2/g_bg_g.bin" },
    { -1, -1, "car/wheel2/g_bg_g.p64" },
    { -1, -1, "car/wheel2/g_bs_g.bin" },
    { -1, -1, "car/wheel2/g_bs_g.p64" },
    { -1, -1, "car/wheel2/g_g_g.bin" },
    { -1, -1, "car/wheel2/g_g_g.p64" },
    { -1, -1, "car/wheel2/g_g_k.bin" },
    { -1, -1, "car/wheel2/g_g_k.p64" },
    { -1, -1, "car/wheel2/g_g_s.bin" },
    { -1, -1, "car/wheel2/g_g_s.p64" },
    { -1, -1, "car/wheel2/g_k_g.bin" },
    { -1, -1, "car/wheel2/g_k_g.p64" },
    { -1, -1, "car/wheel2/g_k_k.bin" },
    { -1, -1, "car/wheel2/g_k_k.p64" },
    { -1, -1, "car/wheel2/g_kg_g.bin" },
    { -1, -1, "car/wheel2/g_kg_g.p64" },
    { -1, -1, "car/wheel2/g_ks_g.bin" },
    { -1, -1, "car/wheel2/g_ks_g.p64" },
    { -1, -1, "car/wheel2/g_s_g.bin" },
    { -1, -1, "car/wheel2/g_s_g.p64" },
    { -1, -1, "car/wheel2/g_s_s.bin" },
    { -1, -1, "car/wheel2/g_s_s.p64" },
    { -1, -1, "car/wheel2/k_K_K.bin" },
    { -1, -1, "car/wheel2/k_K_K.p64" },
    { -1, -1, "car/wheel2/k_g_g.bin" },
    { -1, -1, "car/wheel2/k_g_g.p64" },
    { -1, -1, "car/wheel2/k_g_k.bin" },
    { -1, -1, "car/wheel2/k_g_k.p64" },
    { -1, -1, "car/wheel2/k_k_g.bin" },
    { -1, -1, "car/wheel2/k_k_g.p64" },
    { -1, -1, "car/wheel2_1/k_k_s.bin" },
    { -1, -1, "car/wheel2_1/k_k_s.p64" },
    { -1, -1, "car/wheel2_1/k_s_k.bin" },
    { -1, -1, "car/wheel2_1/k_s_k.p64" },
    { -1, -1, "car/wheel2_1/k_s_s.bin" },
    { -1, -1, "car/wheel2_1/k_s_s.p64" },
    { -1, -1, "car/wheel2_1/s_bg_s.bin" },
    { -1, -1, "car/wheel2_1/s_bg_s.p64" },
    { -1, -1, "car/wheel2_1/s_bs_s.bin" },
    { -1, -1, "car/wheel2_1/s_bs_s.p64" },
    { -1, -1, "car/wheel2_1/s_g_g.bin" },
    { -1, -1, "car/wheel2_1/s_g_g.p64" },
    { -1, -1, "car/wheel2_1/s_g_s.bin" },
    { -1, -1, "car/wheel2_1/s_g_s.p64" },
    { -1, -1, "car/wheel2_1/s_k_k.bin" },
    { -1, -1, "car/wheel2_1/s_k_k.p64" },
    { -1, -1, "car/wheel2_1/s_k_s.bin" },
    { -1, -1, "car/wheel2_1/s_k_s.p64" },
    { -1, -1, "car/wheel2_1/s_kg_s.bin" },
    { -1, -1, "car/wheel2_1/s_kg_s.p64" },
    { -1, -1, "car/wheel2_1/s_ks_s.bin" },
    { -1, -1, "car/wheel2_1/s_ks_s.p64" },
    { -1, -1, "car/wheel2_1/s_s_g.bin" },
    { -1, -1, "car/wheel2_1/s_s_g.p64" },
    { -1, -1, "car/wheel2_1/s_s_k.bin" },
    { -1, -1, "car/wheel2_1/s_s_k.p64" },
    { -1, -1, "car/wheel2_1/s_s_s.bin" },
    { -1, -1, "car/wheel2_1/s_s_s.p64" },
    { -1, -1, "car/wheel3/brack.bin" },
    { -1, -1, "car/wheel3/brack.p64" },
    { -1, -1, "car/wheel3/gold.bin" },
    { -1, -1, "car/wheel3/gold.p64" },
    { -1, -1, "car/wheel3/silver.bin" },
    { -1, -1, "car/wheel3/silver.p64" },
    { -1, -1, "car/wheel4/b_g.bin" },
    { -1, -1, "car/wheel4/b_g.p64" },
    { -1, -1, "car/wheel4/b_s.bin" },
    { -1, -1, "car/wheel4/b_s.p64" },
    { -1, -1, "car/wheel4/gold.bin" },
    { -1, -1, "car/wheel4/gold.p64" },
    { -1, -1, "car/wheel4/r_g.bin" },
    { -1, -1, "car/wheel4/r_g.p64" },
    { -1, -1, "car/wheel4/r_s.bin" },
    { -1, -1, "car/wheel4/r_s.p64" },
    { -1, -1, "car/wheel4/silver.bin" },
    { -1, -1, "car/wheel4/silver.p64" },
    { -1, -1, "car/wheel5/black.bin" },
    { -1, -1, "car/wheel5/black.p64" },
    { -1, -1, "car/wheel5/gold.bin" },
    { -1, -1, "car/wheel5/gold.p64" },
    { -1, -1, "car/wheel5/silver.bin" },
    { -1, -1, "car/wheel5/silver.p64" },
    { -1, -1, "car/wheel6/black.bin" },
    { -1, -1, "car/wheel6/black.p64" },
    { -1, -1, "car/wheel6/bule.bin" },
    { -1, -1, "car/wheel6/bule.p64" },
    { -1, -1, "car/wheel6/red.bin" },
    { -1, -1, "car/wheel6/red.p64" },
    { -1, -1, "ecar/b_22/b_22.bin" },
    { -1, -1, "ecar/b_22/lblue.p64" },
    { -1, -1, "ecar/b_22/pink.p64" },
    { -1, -1, "ecar/c_15/c_15.bin" },
    { -1, -1, "ecar/c_15/red.p64" },
    { -1, -1, "ecar/c_15/white.p64" },
    { -1, -1, "ecar/c_31/brown.p64" },
    { -1, -1, "ecar/c_31/c_31.bin" },
    { -1, -1, "ecar/c_31/gold.p64" },
    { -1, -1, "ecar/d_21/d_21.bin" },
    { -1, -1, "ecar/d_21/orange.p64" },
    { -1, -1, "ecar/d_21/yellow.p64" },
    { -1, -1, "ecar/devil/black.p64" },
    { -1, -1, "ecar/devil/blue.p64" },
    { -1, -1, "ecar/devil/devil.bin" },
    { -1, -1, "ecar/devil/orange.p64" },
    { -1, -1, "ecar/gang/brown.p64" },
    { -1, -1, "ecar/gang/gang.bin" },
    { -1, -1, "ecar/gang/purple.p64" },
    { -1, -1, "ecar/imp58/imp58.bin" },
    { -1, -1, "ecar/imp58/lblue.p64" },
    { -1, -1, "ecar/imp58/red.p64" },
    { -1, -1, "ecar/imp59/black.p64" },
    { -1, -1, "ecar/imp59/imp59.bin" },
    { -1, -1, "ecar/imp59/purple.p64" },
    { -1, -1, "ecar/imp62/blue.p64" },
    { -1, -1, "ecar/imp62/imp62.bin" },
    { -1, -1, "ecar/imp62/red.p64" },
    { -1, -1, "ecar/j_low/j_low.bin" },
    { -1, -1, "ecar/j_low/orange.p64" },
    { -1, -1, "ecar/j_low/pink.p64" },
    { -1, -1, "ecar/markv/blue.p64" },
    { -1, -1, "ecar/markv/green.p64" },
    { -1, -1, "ecar/markv/markv.bin" },
    { -1, -1, "ecar/monte/green.p64" },
    { -1, -1, "ecar/monte/monte.bin" },
    { -1, -1, "ecar/monte/pink.p64" },
    { -1, -1, "ecar/toun/black.p64" },
    { -1, -1, "ecar/toun/toun.bin" },
    { -1, -1, "ecar/toun/white.p64" },
    { -1, -1, "ending1.pss" },
    { -1, -1, "ending2.pss" },
    { -1, -1, "iop/atad.irx" },
    { -1, -1, "iop/libsd.irx" },
    { -1, -1, "iop/mcman.irx" },
    { -1, -1, "iop/mcserv.irx" },
    { -1, -1, "iop/mcxman.irx" },
    { -1, -1, "iop/mcxserv.irx" },
    { -1, -1, "iop/moddelay.irx" },
    { -1, -1, "iop/modhsyn.irx" },
    { -1, -1, "iop/modmidi.irx" },
    { -1, -1, "iop/modmono.irx" },
    { -1, -1, "iop/modmsin.irx" },
    { -1, -1, "iop/modsein.irx" },
    { -1, -1, "iop/modsesq.irx" },
    { -1, -1, "iop/modssyn.irx" },
    { -1, -1, "iop/msifrpc.irx" },
    { -1, -1, "iop/mtapman.irx" },
    { -1, -1, "iop/padman.irx" },
    { -1, -1, "iop/pcmstm.irx" },
    { -1, -1, "iop/pppoe.irx" },
    { -1, -1, "iop/sdrdrv.irx" },
    { -1, -1, "iop/sio2d.irx" },
    { -1, -1, "iop/sio2man.irx" },
    { -1, -1, "iop/smap.irx" },
    { -1, -1, "iop/snddrv.irx" },
    { -1, -1, "iop/spucodec.irx" },
    { -1, -1, "iop/usbd.irx" },
    { -1, -1, "iop/usbmouse.irx" },
    { -1, -1, "major/dance.bin" },
    { -1, -1, "major/dance.p64" },
    { -1, -1, "major/event.bin" },
    { -1, -1, "major/event.p64" },
    { -1, -1, "major/hop.bin" },
    { -1, -1, "major/hop.p64" },
    { -1, -1, "major/street.bin" },
    { -1, -1, "major/street.p64" },
    { -1, -1, "major/svisiter.bin" },
    { -1, -1, "major/svisiter.p64" },
    { -1, -1, "major/visitor.bin" },
    { -1, -1, "major/visitor.p64" },
    { -1, -1, "miner/dance.bin" },
    { -1, -1, "miner/dance.p64" },
    { -1, -1, "miner/event.bin" },
    { -1, -1, "miner/event.p64" },
    { -1, -1, "miner/hop.bin" },
    { -1, -1, "miner/hop.p64" },
    { -1, -1, "miner/street.bin" },
    { -1, -1, "miner/street.p64" },
    { -1, -1, "miner/svisiter.bin" },
    { -1, -1, "miner/svisiter.p64" },
    { -1, -1, "miner/visitor.bin" },
    { -1, -1, "miner/visitor.p64" },
    { -1, -1, "mpic/arcade.p64" },
    { -1, -1, "mpic/arcarsel.p64" },
    { -1, -1, "mpic/area1.p64" },
    { -1, -1, "mpic/area2.p64" },
    { -1, -1, "mpic/area3.p64" },
    { -1, -1, "mpic/area4.p64" },
    { -1, -1, "mpic/area5.p64" },
    { -1, -1, "mpic/areamap.p64" },
    { -1, -1, "mpic/aresult.p64" },
    { -1, -1, "mpic/canvas.p64" },
    { -1, -1, "mpic/glcarsel.p64" },
    { -1, -1, "mpic/maker.p64" },
    { -1, -1, "mpic/menu.p64" },
    { -1, -1, "mpic/nminp.p64" },
    { -1, -1, "mpic/paint.p64" },
    { -1, -1, "mpic/plysel.p64" },
    { -1, -1, "mpic/sample.p64" },
    { -1, -1, "mpic/shop.p64" },
    { -1, -1, "mpic/shoplist.p64" },
    { -1, -1, "mpic/sys.p64" },
    { -1, -1, "mpic/system.p64" },
    { -1, -1, "opening.pss" },
    { -1, -1, "ps_kanji.bin" },
    { -1, -1, "radical/dance.bin" },
    { -1, -1, "radical/dance.p64" },
    { -1, -1, "radical/effect.bin" },
    { -1, -1, "radical/effect.p64" },
    { -1, -1, "radical/event.bin" },
    { -1, -1, "radical/event.p64" },
    { -1, -1, "radical/hop.bin" },
    { -1, -1, "radical/hop.p64" },
    { -1, -1, "radical/street.bin" },
    { -1, -1, "radical/street.p64" },
    { -1, -1, "radical/svisiter.bin" },
    { -1, -1, "radical/svisiter.p64" },
    { -1, -1, "radical/visitor.bin" },
    { -1, -1, "radical/visitor.p64" },
    { -1, -1, "slum/dance.bin" },
    { -1, -1, "slum/dance.p64" },
    { -1, -1, "slum/effect.bin" },
    { -1, -1, "slum/effect.p64" },
    { -1, -1, "slum/event.bin" },
    { -1, -1, "slum/event.p64" },
    { -1, -1, "slum/hop.bin" },
    { -1, -1, "slum/hop.p64" },
    { -1, -1, "slum/street.bin" },
    { -1, -1, "slum/street.p64" },
    { -1, -1, "slum/svisiter.bin" },
    { -1, -1, "slum/svisiter.p64" },
    { -1, -1, "slum/visitor.bin" },
    { -1, -1, "slum/visitor.p64" },
    { -1, -1, "stream.bin" },
    { -1, -1, "street.mpi" },
    { -1, -1, "take4.ipu" }
};
StDebSelect tDebSel;
StDebSelect tDebSel_old;
StOrder tOrder;
StConfig tConfig;
StSubModeWork tSubWork;
char **gARGV;
int gARGC;
sceCdCLOCK gClock;
int gGameFlag;
StSprite tSprCmn[100];
StSG tSG_Car;
StSG tSG_Car2;
StSG tSG_BG;
StSG tSG_AA;
StSG tSG_Mural;
StSG tSG_Flower;
StSG tSG_Waza;
StSG tSG_SidePnt;
StSG tSG_Parts;
StSG tSG_Props;
StSG tSG_TestObj;
StSG tSG_Effect;
StSG tSG_Menu;
StSG tSG_TireF;
StSG tSG_TireR;
StGameStatus tGame_status;
int gPause;

/*
================
Global_init

Sets the globals of this file and the plain tyre to what they are when the program starts
================
*/
void Global_init(void)
{
    int ii;

    tOrder.history_index = -1;
    for (ii = 0; ii < 16; ii++) {
        tOrder.sub_history[ii] = -1;
    }

    tConfig.DrawEventColi = 1;

    tDebSel.stage = 0;
    tDebSel.car1 = 0;
    tDebSel.car1_color = 0;
    tDebSel.car2 = 0;
    tDebSel.car2_color = 0;

    tDebSel_old.stage = 0;
    tDebSel_old.car1 = 0;
    tDebSel_old.car1_color = 0;
    tDebSel_old.car2 = 0;
    tDebSel_old.car2_color = 0;

    gGameFlag = 0;
    gPause = 0;
    CustomTire_init(&tCtmTire_1P);
}

static char pl2[16] = "PLAYER2";

/*
================
GameStatusInit

Empties an old form of the game's status, for an hour of play. Nothing in the game calls it.
================
*/
void GameStatusInit(StGameStatus *stat)
{
    memset(stat, 0, sizeof(StGameStatus));
    strcpy(stat->club_name, "PLAYER1");
    stat->enemy_name = pl2;
    stat->play_time = 3600;
}

/*
================
TuneStatusInit

Empty. Nothing in the game calls it.
================
*/
void TuneStatusInit(StTuneStatus *stat)
{
}

/*
================
SetMainMode

Goes over to another mode, one of ENUM_SCENE_TBL. The function of the present one sees it by tOrder.main_mode and returns. The last 16 modes are
written down.
================
*/
void SetMainMode(int mode)
{
    tOrder.history_index++;
    if (tOrder.history_index >= 16) {
        tOrder.history_index = 0;
    }
    tOrder.sub_history[tOrder.history_index] = tOrder.main_mode;
    tOrder.main_mode = mode;
}

/*
================
GetPrevMode

Returns the mode before the present one. Nothing in the game calls it.
================
*/
int GetPrevMode(void)
{
    return tOrder.sub_history[tOrder.history_index];
}

/*
================
SubModeWorkInit

Begins a mode with its first step, sub_mode 0, and with empty tSubWork. Each function of a mode calls it first.
================
*/
void SubModeWorkInit(void)
{
    tOrder.sub_mode = 0;
    tOrder.sub_mode_timer = 0;
    memset(&tSubWork, 0, sizeof(StSubModeWork));
}

/*
================
cmn_fadein_wait

A step of a mode: waits until the picture is there, then goes on with the next step
================
*/
void cmn_fadein_wait(void)
{
    if (!tSysFade.IsBlackFading) {
        tOrder.sub_mode++;
    }
}

/*
================
cmn_fadeout_wait

A step of a mode, its last: waits until the screen is black, then goes over to the mode that cmn_fadeOut_submode() was given
================
*/
void cmn_fadeout_wait(void)
{
    if (tSysFade.IsBlackOut) {
        SetMainMode(tOrder.fadeout_exit_mode);
    }
}

/*
================
cmn_fadeOut_submode

Leaves a mode: the screen turns black while the step sub_mode is running, mostly cmn_fadeout_wait(), and the mode `exit` comes next
================
*/
void cmn_fadeOut_submode(int sub_mode, int exit)
{
    Fade_ReqFadeOut(4, 1);
    tOrder.sub_mode = sub_mode;
    tOrder.fadeout_exit_mode = exit;
}

int cmn_sprt_cnt = 0;

/*
================
CmnSprt_frame_init

Gives back all sprites of CmnSprt_get(). A mode calls it at the beginning of each frame.
================
*/
void CmnSprt_frame_init(void)
{
    cmn_sprt_cnt = 0;
}

/*
================
CmnSprt_get

Returns a sprite that nobody uses in this frame, or NULL when all 100 are given out
================
*/
StSprite *CmnSprt_get(void)
{
    StSprite *spr;    // our name

if (cmn_sprt_cnt >= 100) {
        return NULL;
    }
    spr = &tSprCmn[cmn_sprt_cnt];
    cmn_sprt_cnt++;
    return spr;
}

/*
================
randam_reset

Starts the random numbers with the second that the clock shows
================
*/
void randam_reset(void)
{
    sceCdCLOCK clk;

    sceCdReadClock(&clk);
    srand(clk.second);
    return;
}
