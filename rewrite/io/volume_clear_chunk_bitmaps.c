/* GT PSP EBOOT 0x0030DE3C - forget which 64 KiB install chunks were checked / found valid. */
#include "gtvol.h"

void *volume_clear_chunk_bitmaps(GtVol *vol)
{
    gt_memset(GT_LOAD_P(u8, vol->chunk_checked), 0, vol->bitmap_bytes);
    return gt_memset(GT_LOAD_P(u8, vol->chunk_valid), 0, vol->bitmap_bytes);
}
