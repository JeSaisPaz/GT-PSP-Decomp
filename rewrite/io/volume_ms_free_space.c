/* GT PSP EBOOT 0x0030E13C - [vslot 0xC4] free Memory Stick bytes, 0 on error. */
#include "gtvol.h"

s64 volume_ms_free_space(GtVol *vol)
{
    s64 n;

    (void)vol;
    n = gt_ms_free_bytes();
    if (n < 0)
        return 0;
    return n;
}
