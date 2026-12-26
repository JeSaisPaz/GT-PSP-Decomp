/* GT PSP EBOOT 0x0030E97C - (re)open an open file's data on GT.VOL at its current position. */
#include "gtvol.h"

void volume_file_use_disc(GtVol *vol, GtFsRequest *req)
{
    GtVolOpenFile *file;
    u32 base;
    s32 fd;

    file = GT_LOAD_P(GtVolOpenFile, req->file);
    if (file->fd >= 0)
        gt_io_close(file->fd);
    base = file->base;
    if (file->source > 0) {
        /* base was relative to the install copy: make it a GT.VOL offset again */
        base += vol->data_offset;
        file->base = base;
    }
    fd = volume_open_at(vol, vol->vol_path, base + file->pos);
    file->source = -1;
    file->fd = fd;
}
