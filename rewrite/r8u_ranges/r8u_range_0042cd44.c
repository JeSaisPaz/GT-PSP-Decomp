/* GT PSP EBOOT 0x0042cd44 - constructs count managed references from src into dest */
#include "r8u_ranges.h"

void r8u_range_0042cd44(R8uRefSlot *dest, u32 count, const R8uRefSlot *src)
{
    u32 i;
    for (i = 0; i < count; ++i) {
        if (dest != 0)
            r8u_ref_construct_00384f44(dest, src);
        ++dest;
    }
}
