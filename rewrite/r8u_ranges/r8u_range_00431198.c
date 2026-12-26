/* GT PSP EBOOT 0x00431198 - destroys managed reference at field +4 of 12-byte elements */
#include "r8u_ranges.h"

void r8u_range_00431198(R8uElem12Mid *first, R8uElem12Mid *last)
{
    for (; first != last; ++first)
        r8u_release_002579ec(&first->f4);
}
