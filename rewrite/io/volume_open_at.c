/* GT PSP EBOOT 0x0030DF8C - open a file read-only positioned at offset; fd, or -1. */
#include "gtvol.h"

s32 volume_open_at(GtVol *vol, const char *path, u32 offset)
{
    s32 fd;

    (void)vol;
    fd = gt_io_open(path, PSP_O_RDONLY, 0);
    if (fd >= 0) {
        if (gt_io_lseek(fd, offset, PSP_SEEK_SET) >= 0)
            return fd;
        gt_io_close(fd);
    }
    return -1;
}
