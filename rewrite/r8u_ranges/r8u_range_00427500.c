/* GT PSP EBOOT 0x00427500 - destroys 12-byte managed objects in [first,last) */
#include "r8u_ranges.h"

void r8u_range_00427500(R8uElem12 *first, R8uElem12 *last)
{
    for (; first != last; ++first) {
        r8u_release_002579ec(&first->f8);
        r8u_destroy_00265d68(first);
    }
}
