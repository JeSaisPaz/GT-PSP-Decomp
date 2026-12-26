/* GT PSP EBOOT 0x004311dc - releases managed reference slots in [first,last) */
#include "r8u_ranges.h"

void r8u_range_004311dc(R8uRefSlot *first, R8uRefSlot *last)
{
    for (; first != last; ++first)
        r8u_release_002579ec(&first->slot);
}
