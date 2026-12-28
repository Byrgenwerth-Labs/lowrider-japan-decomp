// scn.c -- files with a scene: where its cameras, lights and objects stand

#include "common.h"

/*
================
Scn_init

Empties a scene file without freeing anything
================
*/
void Scn_init(StScnFile *scn)
{
    scn->hd.file_size = 0;
    scn->alloc = 0;
    scn->hd.num = 0;
    scn->whole_data = NULL;
}

/*
================
Scn_destroy

Frees the data of a scene file that Scn_read() loaded, and empties it
================
*/
void Scn_destroy(StScnFile *scn)
{
    if (scn->alloc && scn->hd.magic[3] == 0 && scn->whole_data) {
        Qfree(scn->whole_data);
    }
    Scn_init(scn);
}

/*
================
Scn_read

Loads a scene file. Returns 1.
================
*/
int Scn_read(StScnFile *scn, int file)
{
    StFileInfo *fip;

    fip = FS_open(file, gFsDefaultMedia);
    FS_read(fip, &scn->hd, sizeof(StScnHeader));
    scn->whole_data = Qalloc(scn->hd.file_size - sizeof(StScnHeader));
    FS_read(fip, scn->whole_data, scn->hd.file_size);    // BUG: asks for 32 bytes more than there are left, and than were allocated
    FS_close(fip);

    scn->alloc = 1;
    scn->hd.magic[3] = 0;
    scn->camera = scn->whole_data;
    scn->light = (StScnLight *) ((char *) scn->whole_data + scn->hd.num_camera * scn->hd.camera_node_size);
    scn->data = (StScn *) ((char *) scn->whole_data + scn->hd.num_camera * scn->hd.camera_node_size + scn->hd.num_light * scn->hd.light_node_size);
    return 1;
}

/*
================
Scn_getScn

Returns object idx of a scene file
================
*/
StScn *Scn_getScn(StScnFile *scn, int idx)
{
    return &scn->data[idx];
}

/*
================
Scn_set

Uses a scene file that is in the memory already. The data have to stay there.
================
*/
void Scn_set(StScnFile *scn, char *data)
{
    StScnHeader *hd;    // our name

    hd = (StScnHeader *) data;
    scn->hd = *hd;
    scn->hd.magic[3] = 1;
    scn->whole_data = data + sizeof(StScnHeader);
    scn->alloc = 0;
    scn->camera = scn->whole_data;
    scn->light = (StScnLight *) ((char *) scn->whole_data + scn->hd.num_camera * scn->hd.camera_node_size);
    scn->data = (StScn *) ((char *) scn->whole_data + scn->hd.num_camera * scn->hd.camera_node_size + scn->hd.num_light * scn->hd.light_node_size);
}
