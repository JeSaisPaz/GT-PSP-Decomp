/* GT PSP EBOOT 0x0044b218 - releases the first-field object of each 16-byte element */
#include "r8u_ranges.h"

void r8u_range_0044b218(R8uObj16 *first, R8uObj16 *last)
{
    while (first != last) {
        R8uManaged *obj = GT_LOAD_P(R8uManaged, first->f0);
        ++first;
        if (obj != 0)
            r8u_release_obj_00360654(obj);
    }
}
