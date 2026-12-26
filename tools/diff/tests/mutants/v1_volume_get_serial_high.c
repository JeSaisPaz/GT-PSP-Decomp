/* GT PSP EBOOT 0x0030DE78 - [vslot 0x24] volume serial: the 8 header bytes at +0x08 (build date, seconds since 2001-01-01). */
#include "../../../../rewrite/io/gtvol.h"

u64 volume_get_serial(GtVol *vol)
{
    return ((u64)(vol->serial_hi ^ 1u) << 32) | vol->serial_lo;
}
