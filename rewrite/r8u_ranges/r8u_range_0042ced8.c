/* GT PSP EBOOT 0x0042ced8 - assigns the managed reference at src into each slot of the range */
#include "r8u_ranges.h"

void r8u_range_0042ced8(R8uRefSlot *first, R8uRefSlot *last, const R8uRefSlot *src)
{
    for (; first != last; ++first)
        r8u_ref_assign_003815e0(first, src);
}
