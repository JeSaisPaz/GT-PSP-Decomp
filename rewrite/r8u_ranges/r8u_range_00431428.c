/* GT PSP EBOOT 0x00431428 - copies managed reference slots to dest */
#include "r8u_ranges.h"

R8uRefSlot *r8u_range_00431428(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest)
{
    for (; first != last; ++first) {
        if (dest != 0)
            r8u_refcopy_00257a78(dest, first);
        ++dest;
    }
    return dest;
}
