/* GT PSP EBOOT 0x0042ca6c - constructs managed references from a range into dest */
#include "r8u_ranges.h"

R8uRefSlot *r8u_range_0042ca6c(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest)
{
    for (; first != last; ++first) {
        if (dest != 0)
            r8u_ref_construct_00384f44(dest, first);
        ++dest;
    }
    return dest;
}
