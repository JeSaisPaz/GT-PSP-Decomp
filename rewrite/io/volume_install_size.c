/* GT PSP EBOOT 0x0030E12C - [vslot 0xD0] bytes an install copies: the whole data area (TotalDataSize * 64 KiB). */
#include "gtvol.h"

u64 volume_install_size(GtVol *vol)
{
    return vol->data_chunks << GT_VOL_CHUNK_SHIFT;
}
