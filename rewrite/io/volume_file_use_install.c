/* GT PSP EBOOT 0x0030E9F4 - switch an open file to the Memory Stick install copy (generation > 0);
 * falls back to GT.VOL when the copy cannot be opened or no install is valid. */
#include "gtvol.h"

void volume_file_use_install(GtVol *vol, GtFsRequest *req, s32 generation)
{
    GtVolOpenFile *file;
    u32 base;

    if (generation > 0) {
        file = GT_LOAD_P(GtVolOpenFile, req->file);
        if (file->fd >= 0)
            gt_io_close(file->fd);
        base = file->base;
        if (file->source < 0) {
            /* CONTENTS.DAT holds GT.VOL from data_offset on */
            base -= vol->data_offset;
            file->base = base;
        }
        file->source = generation;
        generation = volume_open_at(vol, vol->install_path, base + file->pos);
        file->fd = generation;
    }
    if (generation < 0)
        volume_file_use_disc(vol, req);
}
