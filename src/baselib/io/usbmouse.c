// usbmouse.c -- mice at the USB ports

#include "common.h"

static void rpccall_end(void *data);

static sceSifClientData cdUsbMouse;
static u_int sdata[8];
static int semaid_rpc;
StUMouse tUMouse;
static u_char info[128];
static u_char location[128];
static char mdata[128];

/*
================
sceUsbMouseInit

Waits until the driver of the mouse answers, on the processor for input and output. It never returns if that goes wrong.
================
*/
int sceUsbMouseInit(void)
{
    unsigned int i;
    struct SemaParam sema_p;

    sema_p.initCount = 1;
    sema_p.maxCount = 1;
    semaid_rpc = CreateSema(&sema_p);
    if (semaid_rpc == -1) {
        while (1) {
        }
    }

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&cdUsbMouse, 0x80000210, 0) < 0) {
            while (1) {
            }
        }
        if (cdUsbMouse.serve) {
            break;
        }

        i = 0x10000;
        while (i--) {
        }
    }
    return 0;
}

/*
================
sceUsbMouseGetInfo

Asks for the mice that are connected. info gets 32 bytes: the number of places, and from byte 2 on whether there is a mouse at each.
================
*/
int sceUsbMouseGetInfo(u_char *info)
{
    int ret;    // our name

    WaitSema(semaid_rpc);
    ret = sceSifCallRpc(&cdUsbMouse, 1, SIF_RPCM_NOWAIT, sdata, sizeof(sdata), info, 32, rpccall_end, 0);
    return ret;
}

/*
================
sceUsbMouseRead

Asks for the next movement of mouse no. data gets 32 bytes, a StMouseParam first.
================
*/
int sceUsbMouseRead(u_int no, char *data)
{
    int ret = 0;    // our name

    WaitSema(semaid_rpc);
    sdata[0] = no;
    sceSifCallRpc(&cdUsbMouse, 2, SIF_RPCM_NOWAIT, sdata, sizeof(sdata), data, 32, rpccall_end, 0);
    return ret;
}

/*
================
sceUsbMouseGetLocation

Asks where mouse no is connected
================
*/
int sceUsbMouseGetLocation(int no, u_char *location)
{
    int ret;    // our name

    WaitSema(semaid_rpc);
    sdata[0] = no;
    ret = sceSifCallRpc(&cdUsbMouse, 3, SIF_RPCM_NOWAIT, sdata, sizeof(sdata), location, 32, rpccall_end, 0);
    return ret;
}

/*
================
sceUsbMouseSync

Waits for the last answer with mode 0, or returns with mode 1 whether it is still to come
================
*/
int sceUsbMouseSync(int mode)
{
    switch (mode) {
    default:
        return -1;
    case 0:
        WaitSema(semaid_rpc);
        SignalSema(semaid_rpc);
        return 0;
    case 1:
        return sceSifCheckStatRpc(&cdUsbMouse);
    }
}

/*
================
rpccall_end

Called when an answer has come: lets the next call begin
================
*/
static void rpccall_end(void *data)
{
    iSignalSema(semaid_rpc);
}

/*
================
UsbMouse_init

Forgets all mice
================
*/
void UsbMouse_init(void)
{
    memset(&tUMouse, 0, sizeof(tUMouse));
}

/*
================
UsbMouse_num_device

Returns how many mice are connected
================
*/
int UsbMouse_num_device(void)
{
    return tUMouse.num_device;
}

/*
================
UsbMouse_change_device

Returns whether a mouse was connected or taken away since the last frame
================
*/
int UsbMouse_change_device(void)
{
    return tUMouse.change_usb_mouse;
}

/*
================
UsbMouse_getParam

Returns the last movement of a mouse, or NULL if it has none
================
*/
StMouseParam *UsbMouse_getParam(int mouse)
{
    if (tUMouse.is_data[mouse]) {
        return &tUMouse.um[mouse];
    }
    return NULL;
}

/*
================
UsbMouse_read

Reads all mice and returns their number. Of several movements since the last frame only the last one counts.
================
*/
int UsbMouse_read(void)
{
    int ii;
    int num_dev;

    if (sceUsbMouseGetInfo(info)) {
        return 0;
    }

    sceUsbMouseSync(0);
    num_dev = 0;
    for (ii = 0; ii < info[0]; ii++) {
        tUMouse.is_data[ii] = 0;
        tUMouse.is_device[ii] = 0;
        if (info[ii + 2]) {
            if (sceUsbMouseGetLocation(ii, location)) {
                continue;
            }

            num_dev++;
            tUMouse.is_device[ii] = 1;
            sceUsbMouseSync(0);
            while (1) {
                if (sceUsbMouseRead(ii, mdata)) {
                    break;
                }

                sceUsbMouseSync(0);
                if (!mdata[0]) {
                    break;
                }

                tUMouse.is_data[ii] = 1;
                tUMouse.um[0].button = 1;    // BUG: of the first mouse, whichever was read. The next line undoes it when that is the one
                tUMouse.um[num_dev - 1] = *(StMouseParam *) mdata;    // BUG: counts the mice, where everything else counts the places
            }
        }
    }

    tUMouse.num_device = num_dev;
    tUMouse.change_usb_mouse = 0;
    for (ii = 0; ii < 8; ii++) {
        if (tUMouse.is_device[ii] != tUMouse.is_device_old[ii]) {
            tUMouse.change_usb_mouse = 1;
        }
        tUMouse.is_device_old[ii] = tUMouse.is_device[ii];
    }
    return num_dev;
}
