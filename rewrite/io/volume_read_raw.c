/* GT PSP EBOOT 0x0030DF30 - read len bytes of GT.VOL at a byte offset (no decryption). */
#include "gtvol.h"

s32 volume_read_raw(GtVol *vol, u32 offset, void *dst, u32 len)
{
    gt_io_lseek(vol->vol_fd, offset, PSP_SEEK_SET);
    return gt_io_read_full(vol->vol_fd, dst, len);
}
